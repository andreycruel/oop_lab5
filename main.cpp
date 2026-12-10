#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>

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

    LinkedList& operator=(LinkedList other) noexcept {
        swap(other);
        return *this;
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

    T& operator[](std::size_t index) {
        if (index >= size_) {
            throw std::out_of_range("List index out of range");
        }
        ListNode<T>* node = head_;
        for (std::size_t i = 0; i < index; ++i) {
            node = node->next;
        }
        return node->value;
    }

    const T& operator[](std::size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("List index out of range");
        }
        const ListNode<T>* node = head_;
        for (std::size_t i = 0; i < index; ++i) {
            node = node->next;
        }
        return node->value;
    }

    bool operator==(const LinkedList& other) const {
        if (size_ != other.size_) {
            return false;
        }
        const ListNode<T>* left = head_;
        const ListNode<T>* right = other.head_;
        while (left != nullptr) {
            if (!(left->value == right->value)) {
                return false;
            }
            left = left->next;
            right = right->next;
        }
        return true;
    }

    bool operator!=(const LinkedList& other) const {
        return !(*this == other);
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
        out << list.size_;
        for (ListNode<T>* node = list.head_; node != nullptr; node = node->next) {
            out << ' ' << node->value;
        }
        return out;
    }

    friend std::istream& operator>>(std::istream& in, LinkedList& list) {
        long long count;
        if (!(in >> count)) {
            return in;
        }
        if (count < 0) {
            in.setstate(std::ios::failbit);
            return in;
        }
        LinkedList temporary;
        for (long long i = 0; i < count; ++i) {
            T value;
            if (!(in >> value)) {
                return in;
            }
            temporary.pushBack(value);
        }
        list.swap(temporary);
        return in;
    }
};

int main() {
    LinkedList<int> list;
    std::cout << "Enter count and elements: ";
    if (!(std::cin >> list)) {
        std::cerr << "Invalid list input.\n";
        return 1;
    }
    LinkedList<int> copy(list);
    LinkedList<int> assigned;
    assigned = list;
    std::cout << "List: " << list << '\n';
    std::cout << "Size: " << list.size() << '\n';
    std::cout << "Copy equals list: " << (copy == list ? "yes" : "no") << '\n';
    std::cout << "Assigned equals list: " << (assigned == list ? "yes" : "no") << '\n';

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

    long long index;
    int replacement;
    std::cout << "Enter index and replacement value: ";
    if (!(std::cin >> index >> replacement) || index < 0 ||
        static_cast<unsigned long long>(index) >= list.size()) {
        std::cerr << "Invalid index or value.\n";
        return 1;
    }
    list[static_cast<std::size_t>(index)] = replacement;
    std::cout << "After replacement: " << list << '\n';
    std::cout << "Copy differs from list: " << (copy != list ? "yes" : "no") << '\n';

    list.popFront();
    list.popBack();
    std::cout << "After removing: " << list << '\n';

    list.swap(copy);
    std::cout << "After swap, list: " << list << '\n';
    std::cout << "After swap, copy: " << copy << '\n';
    return 0;
}
