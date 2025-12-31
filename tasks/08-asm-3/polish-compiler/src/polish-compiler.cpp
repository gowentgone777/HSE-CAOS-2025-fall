#include <polish-compiler.hpp>

#include <overload.hpp>

#include <cstring>
#include <sys/mman.h>
#include <vector>

struct PolishCompiler::Impl {
    std::vector<void*> pages_;
    std::vector<size_t> sizes_;

    ~Impl() {
        for (size_t i = 0; i < pages_.size(); i++) {
            munmap(pages_[i], sizes_[i]);
        }
    }

    void* Compile(std::span<const PolishOp> program, size_t nargs) {
        int64_t stack_size = static_cast<int64_t>(nargs);

        for (const auto& op : program) {
            bool valid = std::visit(
                Overload{
                    [&stack_size](BinaryOp) {
                        if (stack_size < 2) {
                            return false;
                        }
                        stack_size--;
                        return true;
                    },
                    [&stack_size](Duplicate op) {
                        if (static_cast<int64_t>(op.from) >= stack_size) {
                            return false;
                        }
                        stack_size++;
                        return true;
                    },
                    [&stack_size](Push) {
                        stack_size++;
                        return true;
                    },
                    [&stack_size](Pop) {
                        if (stack_size < 1) {
                            return false;
                        }
                        stack_size--;
                        return true;
                    },
                    [&stack_size](Swap) {
                        if (stack_size < 2) {
                            return false;
                        }
                        return true;
                    },
                    [&stack_size](TraceElement op) {
                        if (static_cast<int64_t>(op.index) >= stack_size) {
                            return false;
                        }
                        return true;
                    },
                },
                op);
            if (!valid) {
                return nullptr;
            }
        }

        if (stack_size != 1) {
            return nullptr;
        }

        std::vector<uint8_t> code;

        auto emit = [&code](std::initializer_list<uint8_t> bytes) {
            for (uint8_t b : bytes) {
                code.push_back(b);
            }
        };

        auto emit_bytes = [&code](const uint8_t* bytes, size_t len) {
            for (size_t i = 0; i < len; i++) {
                code.push_back(bytes[i]);
            }
        };

        const uint8_t* push_regs[] = {
            (const uint8_t*)"\x57",     (const uint8_t*)"\x56",
            (const uint8_t*)"\x52",     (const uint8_t*)"\x51",
            (const uint8_t*)"\x41\x50", (const uint8_t*)"\x41\x51",
        };
        const size_t push_reg_lens[] = {1, 1, 1, 1, 2, 2};

        for (size_t i = 0; i < nargs; i++) {
            emit_bytes(push_regs[i], push_reg_lens[i]);
        }

        size_t current_stack_size = nargs;

        for (const auto& op : program) {
            std::visit(
                Overload{
                    [&](BinaryOp op) {
                        current_stack_size--;
                        switch (op.kind) {
                        case BinaryOp::Add:
                            emit({0x58});
                            emit({0x48, 0x01, 0x04, 0x24});
                            break;
                        case BinaryOp::Sub:
                            emit({0x58});
                            emit({0x48, 0x29, 0x04, 0x24});
                            break;
                        case BinaryOp::Mult:
                            emit({0x58});
                            emit({0x5a});
                            emit({0x48, 0xf7, 0xe2});
                            emit({0x50});
                            break;
                        }
                    },
                    [&](Duplicate op) {
                        current_stack_size++;
                        size_t offset = op.from * 8;
                        if (offset == 0) {
                            emit({0x48, 0x8b, 0x04, 0x24});
                        } else if (offset < 128) {
                            emit({0x48, 0x8b, 0x44, 0x24,
                                  static_cast<uint8_t>(offset)});
                        } else {
                            emit({0x48, 0x8b, 0x84, 0x24});
                            uint32_t off32 = static_cast<uint32_t>(offset);
                            emit({static_cast<uint8_t>(off32),
                                  static_cast<uint8_t>(off32 >> 8),
                                  static_cast<uint8_t>(off32 >> 16),
                                  static_cast<uint8_t>(off32 >> 24)});
                        }
                        emit({0x50});
                    },
                    [&](Push op) {
                        current_stack_size++;
                        if (op.value <= 0x7FFFFFFF) {
                            emit({0x68});
                            emit({static_cast<uint8_t>(op.value),
                                  static_cast<uint8_t>(op.value >> 8),
                                  static_cast<uint8_t>(op.value >> 16),
                                  static_cast<uint8_t>(op.value >> 24)});
                        } else {
                            emit({0xb8});
                            emit({static_cast<uint8_t>(op.value),
                                  static_cast<uint8_t>(op.value >> 8),
                                  static_cast<uint8_t>(op.value >> 16),
                                  static_cast<uint8_t>(op.value >> 24)});
                            emit({0x50});
                        }
                    },
                    [&](Pop) {
                        current_stack_size--;
                        emit({0x48, 0x83, 0xc4, 0x08});
                    },
                    [&](Swap) {
                        emit({0x58});
                        emit({0x48, 0x87, 0x04, 0x24});
                        emit({0x50});
                    },
                    [&](TraceElement op) {
                        bool need_align = (current_stack_size % 2 == 0);
                        size_t offset = op.index * 8;
                        if (need_align) {
                            offset += 8;
                        }

                        if (need_align) {
                            emit({0x48, 0x83, 0xec, 0x08});
                        }

                        emit({0x48, 0xbf});
                        uint64_t data_addr =
                            reinterpret_cast<uint64_t>(op.data);
                        for (int i = 0; i < 8; i++) {
                            code.push_back(
                                static_cast<uint8_t>(data_addr >> (i * 8)));
                        }

                        if (offset == 0) {
                            emit({0x48, 0x8b, 0x34, 0x24});
                        } else if (offset < 128) {
                            emit({0x48, 0x8b, 0x74, 0x24,
                                  static_cast<uint8_t>(offset)});
                        } else {
                            emit({0x48, 0x8b, 0xb4, 0x24});
                            uint32_t off32 = static_cast<uint32_t>(offset);
                            emit({static_cast<uint8_t>(off32),
                                  static_cast<uint8_t>(off32 >> 8),
                                  static_cast<uint8_t>(off32 >> 16),
                                  static_cast<uint8_t>(off32 >> 24)});
                        }

                        emit({0x48, 0xb8});
                        uint64_t fn_addr =
                            reinterpret_cast<uint64_t>(op.trace_fn);
                        for (int i = 0; i < 8; i++) {
                            code.push_back(
                                static_cast<uint8_t>(fn_addr >> (i * 8)));
                        }
                        emit({0xff, 0xd0});
                        if (need_align) {
                            emit({0x48, 0x83, 0xc4, 0x08});
                        }
                    },
                },
                op);
        }

        emit({0x58});
        emit({0xc3});

        size_t page_size = 4096;
        size_t alloc_size =
            ((code.size() + page_size - 1) / page_size) * page_size;
        void* mem =
            mmap(nullptr, alloc_size, PROT_READ | PROT_WRITE | PROT_EXEC,
                 MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (mem == MAP_FAILED) {
            return nullptr;
        }

        memcpy(mem, code.data(), code.size());
        pages_.push_back(mem);
        sizes_.push_back(alloc_size);

        return mem;
    }
};

PolishCompiler::PolishCompiler() : impl_(std::make_unique<Impl>()) {
}

PolishCompiler::~PolishCompiler() = default;

void* PolishCompiler::Compile(std::span<const PolishOp> program, size_t args) {
    return impl_->Compile(program, args);
}