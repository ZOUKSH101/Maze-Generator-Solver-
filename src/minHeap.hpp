#pragma once

#include <cstddef>
#include <functional>
#include <utility>


/*
    array-backed binary heap. default comparator gives a min-heap.
    used by the a* solver to pop the lowest-f-score frontier cell.
*/
template <typename T, typename Compare = std::less<T>>
class MinHeap
{
    public:
        MinHeap()
            : data_(nullptr), capacity_(0), size_(0), comparator_()
        {}

        explicit MinHeap(Compare comparator)
            : data_(nullptr), capacity_(0), size_(0), comparator_(comparator)
        {}

        ~MinHeap()
        {
            delete[] data_;
        }

        MinHeap(const MinHeap&) = delete;
        MinHeap& operator=(const MinHeap&) = delete;

        /*
            insert a value into the heap.
            args:
                value: element to insert.
            returns:
                void. sift-up restores heap-order.
        */
        void push(const T& value)
        {
            if (size_ == capacity_)
            {
                grow();
            }
            data_[size_] = value;
            siftUp(size_);
            ++size_;
        }

        /*
            remove the top element and return it.
            args:
                none.
            returns:
                the previous root. caller must ensure the heap is non-empty.
        */
        T pop()
        {
            T topValue = std::move(data_[0]);
            --size_;
            if (size_ > 0)
            {
                data_[0] = std::move(data_[size_]);
                siftDown(0);
            }
            return topValue;
        }

        const T& top() const
        {
            return data_[0];
        }

        bool empty() const
        {
            return size_ == 0;
        }

        std::size_t size() const
        {
            return size_;
        }

    private:
        void grow()
        {
            std::size_t newCapacity = capacity_ ? capacity_ * 2 : 16;
            T* newBuffer = new T[newCapacity];
            for (std::size_t copyIndex = 0; copyIndex < size_; ++copyIndex)
            {
                newBuffer[copyIndex] = std::move(data_[copyIndex]);
            }
            delete[] data_;
            data_ = newBuffer;
            capacity_ = newCapacity;
        }

        /*
            bubble data_[index] up while it ranks before its parent.
            args:
                index: starting position in the heap array.
            returns:
                void. moves the element toward the root as needed.
        */
        void siftUp(std::size_t index)
        {
            while (index > 0)
            {
                std::size_t parentIndex = (index - 1) / 2;
                if (comparator_(data_[index], data_[parentIndex]))
                {
                    std::swap(data_[index], data_[parentIndex]);
                    index = parentIndex;
                }
                else
                {
                    // parent already ranks ahead, so the rest of the path to the root is fine.
                    break;
                }
            }
        }

        /*
            push data_[index] down while a child ranks before it.
            args:
                index: starting position in the heap array.
            returns:
                void. moves the element toward the leaves as needed.
        */
        void siftDown(std::size_t index)
        {
            for (;;)
            {
                std::size_t leftChild = 2 * index + 1;
                std::size_t rightChild = 2 * index + 2;
                std::size_t best = index;
                if (leftChild < size_ && comparator_(data_[leftChild], data_[best]))
                {
                    best = leftChild;
                }
                if (rightChild < size_ && comparator_(data_[rightChild], data_[best]))
                {
                    best = rightChild;
                }
                if (best == index)
                {
                    // both children rank behind us, so the subtree below is fine.
                    break;
                }
                std::swap(data_[index], data_[best]);
                index = best;
            }
        }

        T* data_;
        std::size_t capacity_;
        std::size_t size_;
        Compare comparator_;
};
