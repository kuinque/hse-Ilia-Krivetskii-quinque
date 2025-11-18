#pragma once

#include <cstddef>
#include <cstdlib>
#include <exception>
#include <initializer_list>
#include <algorithm>
#include <memory>

class ListBlock {
public:
    ListBlock()
        : block_(std::make_shared<int[]>(kBufSize)),
          begin_(block_.get()),
          end_(block_.get() + kBufSize) {
    }
    int& operator[](size_t idx) {
        return *(block_.get() + idx);
    }
    int* Begin() const {
        return begin_;
    }
    int* End() const {
        return end_;
    }

private:
    std::shared_ptr<int[]> block_;
    int* begin_;
    int* end_;
    static constexpr int kBufSize = 128;
};

class Deque {
public:
    Deque() : Deque(0) {
    }
    Deque(const Deque& rhs) = default;
    Deque(Deque&& rhs) = default;
    explicit Deque(size_t size) : size_(size) {
        blocks_num_ = 1;
        if (size_ != 0) {
            blocks_num_ = (size_ - 1) / kBufSize + 1;
        }
        alloc_size_ = blocks_num_ * kBufSize;
        blocks_ = std::make_shared<std::shared_ptr<ListBlock>[]>(blocks_num_);
        for (size_t block = 0; block < blocks_num_; ++block) {
            blocks_[block].reset(new ListBlock());
        }
        begin_block_ = 0;
        end_block_ = blocks_num_ - 1;
        begin_ = blocks_[begin_block_]->Begin();
        end_ = (blocks_[end_block_]->Begin() + (size_ - ((blocks_num_ - 1) * kBufSize)));
    }

    Deque(std::initializer_list<int> list) : Deque(list.size()) {
        if (!size_) {
            return;
        }
        auto list_ptr = list.begin();
        for (size_t block = 0; block < blocks_num_; ++block) {
            end_ = blocks_[block]->Begin();
            for (size_t bucket = 0; bucket < kBufSize; ++bucket) {
                if (list_ptr != list.end()) {
                    *(end_++) = *(list_ptr++);
                }
            }
        }
        --end_;
    }

    Deque& operator=(Deque rhs) {
        Swap(rhs);
        return *this;
    }

    void Swap(Deque& rhs) {
        std::swap(begin_, rhs.begin_);
        std::swap(end_, rhs.end_);
        std::swap(size_, rhs.size_);
        std::swap(alloc_size_, rhs.alloc_size_);
        std::swap(blocks_num_, rhs.blocks_num_);
        std::swap(blocks_, rhs.blocks_);
    }

    void PushBack(int value) {
        if (size_ == 0) {
            *end_ = value;
            ++size_;
            return;
        }
        ++end_;
        if (end_ == blocks_[end_block_]->End()) {
            end_block_ = (end_block_ + 1) % blocks_num_;
            if (begin_block_ == end_block_) {
                end_block_ = (end_block_ + blocks_num_ - 1) % blocks_num_;
                Reallocate();
                end_block_ = (end_block_ + 1) % blocks_num_;
            }
            end_ = blocks_[end_block_]->Begin();
        }
        *end_ = value;
        ++size_;
    }

    void PopBack() {
        *end_ = 0;
        if (size_ == 1) {
            --size_;
            return;
        }
        if (end_ == blocks_[end_block_]->Begin()) {
            end_block_ = (end_block_ + blocks_num_ - 1) % blocks_num_;
            end_ = blocks_[end_block_]->End();
        }
        --end_;
        --size_;
    }

    void PushFront(int value) {
        if (size_ == 0) {
            *begin_ = value;
            ++size_;
            return;
        }
        if (begin_ == blocks_[begin_block_]->Begin()) {
            begin_block_ = (begin_block_ + blocks_num_ - 1) % blocks_num_;
            if (begin_block_ == end_block_) {
                begin_block_ = (begin_block_ + 1) % blocks_num_;
                Reallocate();
                begin_block_ = (begin_block_ + blocks_num_ - 1) % blocks_num_;
            }
            begin_ = blocks_[begin_block_]->End();
        }
        --begin_;
        *begin_ = value;
        ++size_;
    }

    void PopFront() {
        *begin_ = 0;
        if (size_ == 1) {
            --size_;
            return;
        }
        ++begin_;
        if (begin_ == blocks_[begin_block_]->End()) {
            begin_block_ = (begin_block_ + 1) % blocks_num_;
            begin_ = blocks_[begin_block_]->Begin();
        }
        --size_;
    }

    int& operator[](size_t ind) {
        if (ind >= size_) {
            throw std::exception();
        }
        if (ind < static_cast<size_t>(blocks_[begin_block_]->End() - begin_)) {
            return *(begin_ + ind);
        }
        ind -= static_cast<size_t>(blocks_[begin_block_]->End() - begin_);
        size_t needed_block = (begin_block_ + 1 + (ind / kBufSize)) % blocks_num_;
        ind %= kBufSize;
        return *(blocks_[needed_block]->Begin() + ind);
    }

    int operator[](size_t ind) const {
        if (ind >= size_) {
            throw std::exception();
        }
        if (ind < static_cast<size_t>(blocks_[begin_block_]->End() - begin_)) {
            return *(begin_ + ind);
        }
        ind -= static_cast<size_t>(blocks_[begin_block_]->End() - begin_);
        // int* begin = begin_;
        // while (ind && begin != blocks_[begin_block_]->End()) {
        //     ++begin;
        //     --ind;
        // }
        // if (!ind) {
        //     return *begin;
        // }
        size_t needed_block = (begin_block_ + 1 + (ind / kBufSize)) % blocks_num_;
        ind %= kBufSize;
        return *(blocks_[needed_block]->Begin() + ind);
    }

    size_t Size() const {
        return size_;
    }

    void Clear() {
        size_ = 0;
        blocks_num_ = 1;
        blocks_ = std::make_shared<std::shared_ptr<ListBlock>[]>(blocks_num_);
        blocks_[0].reset(new ListBlock());
        begin_block_ = 0;
        end_block_ = 0;
        begin_ = blocks_[begin_block_]->Begin();
        end_ = blocks_[begin_block_]->Begin();
    }

private:
    void Reallocate() {
        size_t new_alloc_size = alloc_size_ * 2;
        size_t new_blocks_num = blocks_num_ * 2;
        std::shared_ptr<std::shared_ptr<ListBlock>[]> new_blocks(
            std::make_shared<std::shared_ptr<ListBlock>[]>(new_blocks_num));
        size_t new_block_pos = 0;
        for (size_t block = begin_block_; block != end_block_; block = (block + 1) % blocks_num_) {
            new_blocks[new_block_pos++].swap(blocks_[block]);
        }
        new_blocks[new_block_pos++].swap(blocks_[end_block_]);
        begin_block_ = 0;
        end_block_ = new_block_pos - 1;
        while (new_block_pos < new_blocks_num) {
            new_blocks[new_block_pos++].reset(new ListBlock());
        }
        swap(blocks_, new_blocks);
        blocks_num_ = new_blocks_num;
        alloc_size_ = new_alloc_size;
    }

private:
    int* begin_;          // valid pointer to the begining of the deque
    int* end_;            // valid pointer to the end of the deque
    size_t begin_block_;  // valid pos of start block
    size_t end_block_;    // valid pos of the end block
    size_t size_;
    size_t alloc_size_;
    size_t blocks_num_;
    std::shared_ptr<std::shared_ptr<ListBlock>[]> blocks_;
    static constexpr int kBufSize = 128;
};
