#include <coroutine.hpp>

#include <cstdlib>

Coroutine::Coroutine(std::function<void(CoroutineHandle)> body, Stack stack)
    : stack_(std::move(stack)), body_(std::move(body)) {
    SetupMachineContext(&context_, stack_.End(), this);
}

std::unique_ptr<Coroutine>
Coroutine::Create(std::function<void(CoroutineHandle)> body,
                  size_t stack_pages) {
    Stack stack = Stack::Allocate(stack_pages);
    return std::unique_ptr<Coroutine>(
        new Coroutine(std::move(body), std::move(stack)));
}

void Coroutine::Run() {
    body_(this);
    done = true;
    SwitchMachineContext(&context_, &call_ctx_);
    std::abort();
}

void Coroutine::Resume() {
    SwitchMachineContext(&call_ctx_, &context_);
}

void Coroutine::Suspend() {
    SwitchMachineContext(&context_, &call_ctx_);
}

bool Coroutine::IsFinished() const {
    return done;
}
