#include <polish-compiler.hpp>

#include <overload.hpp>

#include <cstring>
#include <sys/mman.h>
#include <vector>

struct PolishCompiler::Impl {
    std::vector<uint8_t> pol;

    inline void Emit(uint8_t byte) {
        pol.push_back(byte);
    }

    inline void Emit(std::initializer_list<uint8_t> bytes) {
        pol.insert(pol.end(), bytes.begin(), bytes.end());
    }

    inline void EmitU32(uint32_t val) {
        pol.push_back(val & 0xFF);
        pol.push_back((val >> 8) & 0xFF);
        pol.push_back((val >> 16) & 0xFF);
        pol.push_back((val >> 24) & 0xFF);
    }

    void* Compile(std::span<const PolishOp> program, size_t nargs) {
        pol.clear();
        pol.reserve(program.size() * 10 + nargs * 3 + 20);

        int stack_depth = nargs;

        static constexpr uint8_t arg_push[][2] = {{0x57, 0},    {0x56, 0},
                                                  {0x52, 0},    {0x51, 0},
                                                  {0x41, 0x50}, {0x41, 0x51}};

        size_t push_count = (nargs > 0) ? nargs - 1 : 0;
        for (size_t i = 0; i < push_count && i < 6; ++i) {
            pol.push_back(arg_push[i][0]);
            if (arg_push[i][1]) {
                pol.push_back(arg_push[i][1]);
            }
        }

        if (nargs > 0 && nargs <= 6) {
            static constexpr uint8_t mov_to_rax[][3] = {
                {0x48, 0x89, 0xF8}, {0x48, 0x89, 0xF0}, {0x48, 0x89, 0xD0},
                {0x48, 0x89, 0xC8}, {0x4C, 0x89, 0xC0}, {0x4C, 0x89, 0xC8}};
            const auto& mov = mov_to_rax[nargs - 1];
            Emit({mov[0], mov[1], mov[2]});
        }

        for (const auto& op : program) {
            bool ok = true;

            switch (op.index()) {
            case 0: {
                if (stack_depth < 2) {
                    ok = false;
                    break;
                }

                const auto& binop = std::get<0>(op);
                switch (binop.kind) {
                case BinaryOp::Add:
                    Emit({0x48, 0x03, 0x04, 0x24, 0x48, 0x83, 0xC4, 0x08});
                    break;
                case BinaryOp::Sub:
                    Emit({0x48, 0x87, 0x04, 0x24, 0x48, 0x2B, 0x04, 0x24, 0x48,
                          0x83, 0xC4, 0x08});
                    break;
                case BinaryOp::Mult:
                    Emit(
                        {0x48, 0x0F, 0xAF, 0x04, 0x24, 0x48, 0x83, 0xC4, 0x08});
                    break;
                }
                stack_depth--;
                break;
            }
            case 1: {
                if (stack_depth <= (int)std::get<1>(op).from) {
                    ok = false;
                    break;
                }

                const auto& dup = std::get<1>(op);
                Emit(0x50);

                if (dup.from > 0) {
                    uint32_t offset = dup.from * 8;
                    if (offset <= 127) {
                        Emit({0x48, 0x8B, 0x44, 0x24, (uint8_t)offset});
                    } else {
                        Emit({0x48, 0x8B, 0x84, 0x24});
                        EmitU32(offset);
                    }
                }
                stack_depth++;
                break;
            }
            case 2: {
                const auto& push = std::get<2>(op);
                if (push.value > 0x7FFFFFFF) {
                    ok = false;
                    break;
                }

                if (stack_depth > 0) {
                    Emit(0x50);
                }

                Emit(0xB8);
                EmitU32(push.value);
                stack_depth++;
                break;
            }
            case 3: {
                if (stack_depth < 1) {
                    ok = false;
                    break;
                }
                if (stack_depth > 1) {
                    Emit(0x58);
                }
                stack_depth--;
                break;
            }
            case 4: {
                if (stack_depth < 2) {
                    ok = false;
                    break;
                }
                Emit({0x48, 0x87, 0x04, 0x24});
                break;
            }
            default:
                ok = false;
                break;
            }

            if (!ok) {
                return nullptr;
            }
        }

        if (stack_depth != 1) {
            return nullptr;
        }

        Emit(0xC3);

        size_t size = pol.size();
        void* mem = mmap(nullptr, size, PROT_READ | PROT_WRITE | PROT_EXEC,
                         MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (mem == MAP_FAILED) {
            return nullptr;
        }

        std::memcpy(mem, pol.data(), size);
        return mem;
    }
};

PolishCompiler::PolishCompiler() : impl_(std::make_unique<Impl>()) {
}

PolishCompiler::~PolishCompiler() = default;

void* PolishCompiler::Compile(std::span<const PolishOp> program, size_t args) {
    return impl_->Compile(program, args);
}