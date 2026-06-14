#pragma once

#include <cstddef>
#include <utility>


/*
    circular-array fifo queue, hand-rolled for the bfs solver.
*/
template <typename T>
class Queue
{
    public:
        Queue()
            : data_(nullptr), capacity_(0), head_(0), tail_(0), size_(0)
        {}

        ~Queue()
        {
            delete[] data_;
        }

        Queue(const Queue&) = delete;
        Queue& operator=(const Queue&) = delete;

        /*
            add value to the back of the queue.
            args: 
                value: element to enqueue.
            returns: 
                void. size grows by 1; buffer doubles if it was full.
        */
        void push(const T& value)
        {
            if (size_ == capacity_)
            {
                grow();
            }
            data_[tail_] = value;
            tail_ = (tail_ + 1) % capacity_;
            ++size_;
        }

        /*
            remove the front element and return it.
            args:
                none.
            returns:
                the removed value. caller must ensure the queue is non-empty.
        */
        T pop()
        {
            T result = std::move(data_[head_]);
            head_ = (head_ + 1) % capacity_;
            --size_;
            return result;
        }

        const T& front() const
        {
            return data_[head_];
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
        /*
            doubles the buffer and re-lays the ring as a flat run starting at 0.
            args:
                none.
            returns:
                void. resets head_ to 0 and tail_ to size_.
        */
        void grow()
        {
            std::size_t newCapacity = capacity_ ? capacity_ * 2 : 8;
            T* newBuffer = new T[newCapacity];
            // unwrap the ring into a flat run so head_ can reset to 0.
            for (std::size_t copyIndex = 0; copyIndex < size_; ++copyIndex)
            {
                newBuffer[copyIndex] = std::move(data_[(head_ + copyIndex) % capacity_]);
            }
            delete[] data_;
            data_ = newBuffer;
            capacity_ = newCapacity;
            head_ = 0;
            tail_ = size_;
        }

        T* data_;
        std::size_t capacity_;
        std::size_t head_;
        std::size_t tail_;
        std::size_t size_;
};
