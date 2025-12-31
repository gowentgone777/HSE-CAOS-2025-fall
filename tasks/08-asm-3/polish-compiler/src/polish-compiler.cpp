#include <polish-compiler.hpp>

#include <cstring>
#include <sys/mman.h>

struct PolishCompiler::Impl {
    static const size_t MAX_POOL = 16 * 1024 * 1024;
    uint8_t* pool = nullptr;
    uint8_t* stack_reg = nullptr;

    Impl() {
        pool = static_cast<uint8_t*>(mmap(0, MAX_POOL,
                                          PROT_READ | PROT_WRITE | PROT_EXEC,
                                          MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
        stack_reg = pool;
    }

    ~Impl() {
        munmap(pool, MAX_POOL);
    }

    void Emit64(uint64_t val) {
        std::memcpy(stack_reg, &val, 8);
        stack_reg += 8;
    }

    void Emit32(uint32_t val) {
        std::memcpy(stack_reg, &val, 4);
        stack_reg += 4;
    }

    void* Compile(std::span<const PolishOp> program, size_t nargs) {

        int64_t stack_size = static_cast<int64_t>(nargs);
        for (const auto& op : program) {
            switch (op.index()) {
            case 0:
                if (stack_size < 2) {
                    return nullptr;
                }
                --stack_size;
                break;
            case 1:
                if ((int64_t)std::get<1>(op).from >= stack_size) {
                    return nullptr;
                }
                ++stack_size;
                break;
            case 2:
                ++stack_size;
                break;
            case 3:
                if (stack_size < 1) {
                    return nullptr;
                }
                --stack_size;
                break;
            case 4:
                if (stack_size < 2) {
                    return nullptr;
                }
                break;
            case 5:
                if ((int64_t)std::get<5>(op).index >= stack_size) {
                    return nullptr;
                }
                break;
            default:
                return nullptr;
            }
        }
        if (stack_size != 1) {
            return nullptr;
        }

        uint8_t* start = stack_reg;

        static constexpr uint8_t push_reg[][2] = {{0x57, 0},    {0x56, 0},
                                                  {0x52, 0},    {0x51, 0},
                                                  {0x41, 0x50}, {0x41, 0x51}};
        static constexpr uint8_t push_lens[] = {1, 1, 1, 1, 2, 2};

        for (size_t i = 0; i < nargs; ++i) {
            *stack_reg++ = push_reg[i][0];
            if (push_lens[i] == 2) {
                *stack_reg++ = push_reg[i][1];
            }
        }

        if (nargs > 0) {
            *stack_reg++ = 0x58;
        }

        size_t stack_depth = (nargs > 0) ? nargs - 1 : 0;
        size_t i = 0;

        while (i < program.size()) {
            const auto& op = program[i];

            switch (op.index()) {
            case 0: {
                switch (std::get<0>(op).kind) {
                case BinaryOp::Add:
                    std::memcpy(stack_reg, "\x48\x03\x04\x24\x48\x83\xC4\x08",
                                8);
                    stack_reg += 8;
                    break;
                case BinaryOp::Sub:
                    std::memcpy(stack_reg,
                                "\x48\x8B\x0C\x24"
                                "\x48\x29\xC1"
                                "\x48\x89\xC8"
                                "\x48\x83\xC4\x08",
                                14);
                    stack_reg += 14;
                    break;
                case BinaryOp::Mult:
                    std::memcpy(stack_reg,
                                "\x48\x0F\xAF\x04\x24\x48\x83\xC4\x08", 9);
                    stack_reg += 9;
                    break;
                }
                --stack_depth;
                break;
            }
            case 1: {
                const auto& cop = std::get<1>(op);
                *stack_reg++ = 0x50;
                ++stack_depth;
                if (cop.from > 0) {
                    uint32_t offset = cop.from * 8;
                    if (offset < 128) {
                        *stack_reg++ = 0x48;
                        *stack_reg++ = 0x8B;
                        *stack_reg++ = 0x44;
                        *stack_reg++ = 0x24;
                        *stack_reg++ = (uint8_t)offset;
                    } else {
                        *stack_reg++ = 0x48;
                        *stack_reg++ = 0x8B;
                        *stack_reg++ = 0x84;
                        *stack_reg++ = 0x24;
                        Emit32(offset);
                    }
                }
                break;
            }
            case 2: {
                const auto& push = std::get<2>(op);
                if (stack_depth > 0 || nargs > 0) {
                    *stack_reg++ = 0x50;
                    ++stack_depth;
                }
                *stack_reg++ = 0xB8;
                Emit32(push.value);
                break;
            }
            case 3: {
                if (stack_depth > 0) {
                    *stack_reg++ = 0x58;
                    --stack_depth;
                }
                break;
            }
            case 4: {
                std::memcpy(stack_reg,
                            "\x48\x8B\x0C\x24"
                            "\x48\x89\x04\x24"
                            "\x48\x89\xC8",
                            11);
                stack_reg += 11;
                break;
            }
            case 5: {
                const auto& trace = std::get<5>(op);
                *stack_reg++ = 0x50;
                bool align = ((stack_depth + 1) % 2) == 0;

                if (align) {
                    std::memcpy(stack_reg, "\x48\x83\xEC\x08", 4);
                    stack_reg += 4;
                }

                uint32_t offset = trace.index * 8;
                if (align) {
                    offset += 8;
                }
                if (offset == 0) {
                    std::memcpy(stack_reg, "\x48\x8B\x34\x24", 4);
                    stack_reg += 4;
                } else if (offset < 128) {
                    *stack_reg++ = 0x48;
                    *stack_reg++ = 0x8B;
                    *stack_reg++ = 0x74;
                    *stack_reg++ = 0x24;
                    *stack_reg++ = (uint8_t)offset;
                } else {
                    *stack_reg++ = 0x48;
                    *stack_reg++ = 0x8B;
                    *stack_reg++ = 0xB4;
                    *stack_reg++ = 0x24;
                    Emit32(offset);
                }

                *stack_reg++ = 0x48;
                *stack_reg++ = 0xBF;
                Emit64((uint64_t)trace.data);

                *stack_reg++ = 0x48;
                *stack_reg++ = 0xB8;
                Emit64((uint64_t)trace.trace_fn);
                std::memcpy(stack_reg, "\xFF\xD0", 2);
                stack_reg += 2;

                if (align) {
                    std::memcpy(stack_reg, "\x48\x83\xC4\x08", 4);
                    stack_reg += 4;
                }

                *stack_reg++ = 0x58;
                break;
            }
            }
            ++i;
        }

        *stack_reg++ = 0xC3;
        return start;
    }
};

PolishCompiler::PolishCompiler() : impl_(std::make_unique<Impl>()) {
}

PolishCompiler::~PolishCompiler() = default;

void* PolishCompiler::Compile(std::span<const PolishOp> program, size_t args) {
    return impl_->Compile(program, args);
}