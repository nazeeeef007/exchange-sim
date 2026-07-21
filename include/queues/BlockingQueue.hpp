#pragma once
/**
 * @file BlockingQueue.hpp
 *
 * Bounded thread-safe blocking queue.
 *
 * This queue is useful for handing work between threads: one or more producers
 * push values, and one or more consumers pop values. Producers block when the
 * queue is full. Consumers block when the queue is empty.
 *
 * What this file teaches:
 * - How std::mutex protects shared state.
 * - How std::condition_variable blocks threads without busy-waiting.
 * - How close() wakes all waiting producers and consumers.
 * - How to support move-only types such as std::unique_ptr<T>.
 * - Why shutdown behavior is part of the data structure contract.
 */
#include <condition_variable>
#include <cstddef>
#include <deque>
#include <mutex>
#include <stdexcept>
#include <utility>

namespace exchange::queues {

template<typename T>
class BlockingQueue {
public:
    explicit BlockingQueue(std::size_t capacity)
        : maxCapacity(capacity) {
        if (capacity == 0) {
            throw std::invalid_argument("BlockingQueue capacity must be greater than zero");
        }
    }

    BlockingQueue(const BlockingQueue&) = delete;
    BlockingQueue& operator=(const BlockingQueue&) = delete;

    bool push(T value) {
        std::unique_lock<std::mutex> lock(mutex);

        notFull.wait(lock, [this]() {
            return closed || queue.size() < maxCapacity;
        });

        if (closed) {
            return false;
        }

        queue.push_back(std::move(value));
        notEmpty.notify_one();
        return true;
    }

    bool pop(T& out) {
        std::unique_lock<std::mutex> lock(mutex);

        notEmpty.wait(lock, [this]() {
            return closed || !queue.empty();
        });

        if (queue.empty()) {
            return false;
        }

        out = std::move(queue.front());
        queue.pop_front();
        notFull.notify_one();
        return true;
    }

    void close() {
        {
            std::lock_guard<std::mutex> lock(mutex);
            closed = true;
        }

        notEmpty.notify_all();
        notFull.notify_all();
    }

    bool isClosed() const {
        std::lock_guard<std::mutex> lock(mutex);
        return closed;
    }

    bool empty() const {
        std::lock_guard<std::mutex> lock(mutex);
        return queue.empty();
    }

    std::size_t size() const {
        std::lock_guard<std::mutex> lock(mutex);
        return queue.size();
    }

    std::size_t capacity() const {
        return maxCapacity;
    }

private:
    const std::size_t maxCapacity;
    mutable std::mutex mutex;
    std::condition_variable notEmpty;
    std::condition_variable notFull;
    std::deque<T> queue;
    bool closed = false;
};

} // namespace exchange::queues

