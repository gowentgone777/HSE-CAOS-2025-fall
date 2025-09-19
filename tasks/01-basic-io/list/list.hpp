#pragma once

#include <utility>

#include <unused.hpp>

class List {
  public:
    List(const List&) = delete;
    List& operator=(const List&) = delete;

    List(List&& other) : List() {
        Swap(other);
    }

    List& operator=(List&& other) {
        List tmp{std::move(other)};
        Swap(tmp);
        return *this;
    }

    List() : tail(nullptr), head(nullptr) {
    }

    ~List() {
        Clear();
    }

    void PushBack(int value) {
        Node* node = new Node();
        node->val = value;
        node->next = nullptr;
        node->prev = tail;

        if (head == nullptr) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }

    void PushFront(int value) {
        Node* node = new Node();
        node->val = value;
        node->next = head;
        node->prev = nullptr;

        if (head == nullptr) {
            head = tail = node;
        } else {
            head->prev = node;
            head = node;
        }
    }

    void PopBack() {
        if (tail == nullptr) {
            return;
        }
        Node* tmp = tail;
        tail = tail->prev;
        if (tail == nullptr) {
            tail = head = nullptr;
        } else {
            tail->next = nullptr;
        }
        delete tmp;
    }

    void PopFront() {
        if (head == nullptr) {
            return;
        }
        Node* tmp = head;
        head = head->next;
        if (head == nullptr) {
            tail = head = nullptr;
        } else {
            head->prev = nullptr;
        }
        delete tmp;
    }

    int& Back() {
        return tail->val;
    }

    int& Front() {
        return head->val;
    }

    bool IsEmpty() const {
        return head == nullptr;
    }

    void Swap(List& other) {
        std::swap(tail, other.tail);
        std::swap(head, other.head);
    }

    void Clear() {
        while (tail != nullptr) {
            PopFront();
        }
    }

    // https://en.cppreference.com/w/cpp/container/list/splice
    // Expected behavior:
    // l1 = {1, 2, 3};
    // l1.Splice({4, 5, 6});
    // l1 == {1, 2, 3, 4, 5, 6};
    void Splice(List& other) {
        if (IsEmpty()) {
            Swap(other);
            return;
        } else if (other.IsEmpty()) {
            return;
        }
        tail->next = other.head;
        other.head->prev = tail;
        tail = other.tail;
        other.head = nullptr;
        other.tail = nullptr;
    }

    template <class F>
    void ForEachElement(F&& f) const {
        Node* basic = head;
        while (basic != nullptr) {
            f(basic->val);
            basic = basic->next;
        }
    }

  private:
    struct Node {
        int val;
        Node* next;
        Node* prev;
    };

    Node* tail;
    Node* head;
};