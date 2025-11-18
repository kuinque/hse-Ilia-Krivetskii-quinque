#pragma once

#include <algorithm>
#include <cstddef>
#include <iterator>

class ListHook {
public:
    ListHook() : prev_(this), next_(this) {
    }

    bool IsLinked() const {
        return (next_ != this && prev_ != this);
    }

    void Unlink() {
        if (next_ == this) {
            return;
        }
        next_->prev_ = prev_;
        prev_->next_ = next_;
        prev_ = this;
        next_ = this;
    }

    // Must unlink element from list
    ~ListHook() {
        Unlink();
    }

    ListHook(const ListHook&) = delete;

private:
    template <class T>
    friend class List;
    ListHook* prev_;
    ListHook* next_;

    // that helper function might be useful
    void LinkBefore(ListHook* other) {
        prev_ = other->prev_;
        next_ = other;
        prev_->next_ = this;
        next_->prev_ = this;
    }
};

template <typename T>
class List : public ListHook {
public:
    class Iterator {
        using IteratorTag = std::bidirectional_iterator_tag;

    public:
        typedef T value_type;
        typedef ptrdiff_t difference_type;
        typedef T* pointer;
        typedef T& reference;
        typedef IteratorTag iterator_category;

        Iterator(ListHook* lh) : it_(lh) {
        }

        Iterator& operator++() {
            it_ = it_->next_;
            return *this;
        }
        Iterator operator++(int) {
            Iterator prev = *this;
            it_ = it_->next_;
            return prev;
        }

        T& operator*() const {
            return *static_cast<T*>(it_);
        }
        T* operator->() const {
            return static_cast<T*>(it_);
        }

        bool operator==(const Iterator& rhs) const {
            return rhs.it_ == it_;
        }
        bool operator!=(const Iterator& rhs) const {
            return rhs.it_ != it_;
        }

    private:
        ListHook* it_;
    };

    List() : dummy_() {
    }
    List(const List&) = delete;
    List(List&& other) {
        dummy_ = other.dummy_;
        other.dummy_.next_ = &other.dummy_;
        other.dummy_.prev_ = &other.dummy_;
    }

    // must unlink all elements from list
    ~List() {
        ListHook* other = dummy_.next_;
        while (other->IsLinked()) {
            auto tmp = other->next_;
            other->Unlink();
            other = tmp;
        }
    }

    List& operator=(const List&) = delete;
    List& operator=(List&& other) {
        dummy_ = other.dummy_;
        other.dummy_.next_ = &other.dummy_;
        other.dummy_.prev_ = &other.dummy_;
        return *this;
    }

    bool IsEmpty() const {
        return !dummy_.IsLinked();
    }
    // that method is allowed to be O(n)
    size_t Size() const {
        if (!dummy_.IsLinked()) {
            return 0;
        }
        size_t sz = 1;
        ListHook* other = dummy_.next_;
        while (other != dummy_.prev_) {
            ++sz;
            other = other->next_;
        }
        return sz;
    }

    // note that IntrusiveList doesn't own elements,
    // and never copies or moves T
    void PushBack(T* elem) {
        ListHook* list_elem = static_cast<ListHook*>(elem);
        list_elem->LinkBefore(&dummy_);
    }

    void PushFront(T* elem) {
        ListHook* list_elem = static_cast<ListHook*>(elem);
        list_elem->LinkBefore(dummy_.next_);
    }

    T& Front() {
        return *(static_cast<T*>(dummy_.next_));
    }
    const T& Front() const {
        return *(static_cast<T*>(dummy_.next_));
    }

    T& Back() {
        return *(static_cast<T*>(dummy_.prev_));
    }
    const T& Back() const {
        return *(static_cast<T*>(dummy_.prev_));
    }

    void PopBack() {
        (dummy_.prev_)->Unlink();
    }
    void PopFront() {
        (dummy_.next_)->Unlink();
    }

    Iterator Begin() {
        return Iterator(dummy_.next_);
    }
    Iterator End() {
        return Iterator(&dummy_);
    }

    // complexity of this function must be O(1)
    Iterator IteratorTo(T* element) {
        return Iterator(static_cast<ListHook*>(element));
    }

private:
    ListHook dummy_;
};

template <typename T>
typename List<T>::Iterator begin(List<T>& list) {  // NOLINT
    return list.Begin();
}

template <typename T>
typename List<T>::Iterator end(List<T>& list) {  // NOLINT
    return list.End();
}
