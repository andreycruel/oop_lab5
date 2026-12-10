#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T>
class ListNode {
public:
    T value;
    ListNode* next;

    explicit ListNode(const T& item) : value(item), next(nullptr) {}
};

template <typename T>
class LinkedList {
private:
    ListNode<T>* head_;
    ListNode<T>* tail_;
    std::size_t size_;

    void clear() noexcept {
        while (head_ != nullptr) {
            ListNode<T>* next = head_->next;
            delete head_;
            head_ = next;
        }
        tail_ = nullptr;
        size_ = 0;
    }

public:
    LinkedList() noexcept : head_(nullptr), tail_(nullptr), size_(0) {}

    LinkedList(const T* items, std::size_t count) : LinkedList() {
        if (items == nullptr && count != 0) {
            throw std::invalid_argument("Null array with nonzero size");
        }
        LinkedList temporary;
        for (std::size_t i = 0; i < count; ++i) {
            temporary.pushBack(items[i]);
        }
        swap(temporary);
    }

    LinkedList(const LinkedList& other) : LinkedList() {
        LinkedList temporary;
        for (ListNode<T>* node = other.head_; node != nullptr; node = node->next) {
            temporary.pushBack(node->value);
        }
        swap(temporary);
    }

    ~LinkedList() {
        clear();
    }

    std::size_t size() const noexcept {
        return size_;
    }

    void swap(LinkedList& other) noexcept {
        std::swap(head_, other.head_);
        std::swap(tail_, other.tail_);
        std::swap(size_, other.size_);
    }

    T* find(const T& key) {
        for (ListNode<T>* node = head_; node != nullptr; node = node->next) {
            if (node->value == key) {
                return &node->value;
            }
        }
        return nullptr;
    }

    const T* find(const T& key) const {
        for (ListNode<T>* node = head_; node != nullptr; node = node->next) {
            if (node->value == key) {
                return &node->value;
            }
        }
        return nullptr;
    }

    void pushFront(const T& value) {
        ListNode<T>* node = new ListNode<T>(value);
        node->next = head_;
        head_ = node;
        if (tail_ == nullptr) {
            tail_ = node;
        }
        ++size_;
    }

    void pushBack(const T& value) {
        ListNode<T>* node = new ListNode<T>(value);
        if (tail_ == nullptr) {
            head_ = node;
        } else {
            tail_->next = node;
        }
        tail_ = node;
        ++size_;
    }

    bool popFront() noexcept {
        if (head_ == nullptr) {
            return false;
        }
        ListNode<T>* old = head_;
        head_ = head_->next;
        delete old;
        --size_;
        if (head_ == nullptr) {
            tail_ = nullptr;
        }
        return true;
    }

    bool popBack() noexcept {
        if (tail_ == nullptr) {
            return false;
        }
        if (head_ == tail_) {
            return popFront();
        }
        ListNode<T>* previous = head_;
        while (previous->next != tail_) {
            previous = previous->next;
        }
        delete tail_;
        tail_ = previous;
        tail_->next = nullptr;
        --size_;
        return true;
    }

    friend std::ostream& operator<<(std::ostream& out, const LinkedList& list) {
        for (ListNode<T>* node = list.head_; node != nullptr; node = node->next) {
            if (node != list.head_) {
                out << ' ';
            }
            out << node->value;
        }
        return out;
    }
};

int main() {
    long long count;
    std::cout << "Enter the number of elements: ";
    if (!(std::cin >> count) || count < 0) {
        std::cerr << "Invalid size.\n";
        return 1;
    }

    std::vector<int> values(static_cast<std::size_t>(count));
    std::cout << "Enter the elements: ";
    for (int& value : values) {
        if (!(std::cin >> value)) {
            std::cerr << "Invalid element.\n";
            return 1;
        }
    }

    LinkedList<int> list(values.data(), values.size());
    LinkedList<int> copy(list);
    std::cout << "List: " << list << '\n';
    std::cout << "Copy: " << copy << '\n';
    std::cout << "Size: " << list.size() << '\n';

    int key;
    std::cout << "Enter a key to find: ";
    if (!(std::cin >> key)) {
        std::cerr << "Invalid key.\n";
        return 1;
    }
    const int* found = list.find(key);
    std::cout << "Found: " << (found != nullptr ? "yes" : "no") << '\n';

    int front;
    int back;
    std::cout << "Enter values for front and back: ";
    if (!(std::cin >> front >> back)) {
        std::cerr << "Invalid values.\n";
        return 1;
    }
    list.pushFront(front);
    list.pushBack(back);
    std::cout << "After adding: " << list << '\n';
    list.popFront();
    list.popBack();
    std::cout << "After removing: " << list << '\n';

    copy.pushBack(100);
    list.swap(copy);
    std::cout << "After swap, list: " << list << '\n';
    std::cout << "After swap, copy: " << copy << '\n';
    return 0;
}
