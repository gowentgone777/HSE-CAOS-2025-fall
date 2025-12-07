#include "table.hpp"

void Table::StartEating(size_t i) {

    if (RightFork(i) != 0) {
        forks_[LeftFork(i)].lock();
        forks_[RightFork(i)].lock();
    } else {
        forks_[RightFork(i)].lock();
        forks_[LeftFork(i)].lock();
    }
}

void Table::StopEating(size_t i) {

    forks_[RightFork(i)].unlock();
    forks_[LeftFork(i)].unlock();
}

size_t Table::RightFork(size_t i) const {
    ++i;
    if (i == forks_.size()) {
        i = 0;
    }
    return i;
}

size_t Table::LeftFork(size_t i) const {
    return i;
}
