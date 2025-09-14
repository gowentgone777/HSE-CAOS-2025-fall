#include "reverse-list.hpp"
#include <utility>

ListNode* Reverse(ListNode* node) {
    ListNode* tail = nullptr;
    ListNode* current = node;
    while (current != nullptr) {
        std::swap(current->next, tail);
        std::swap(tail, current);
    }
    return tail;
}
