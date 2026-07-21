#include "queues/BlockingQueue.hpp"

#include <cassert>
#include <memory>
#include <thread>
#include <vector>

int blockingQueueTests() {
    exchange::queues::BlockingQueue<int> queue(2);

    assert(queue.capacity() == 2);
    assert(queue.empty());
    assert(queue.push(1));
    assert(queue.push(2));
    assert(queue.size() == 2);

    int value = 0;
    assert(queue.pop(value));
    assert(value == 1);
    assert(queue.pop(value));
    assert(value == 2);

    exchange::queues::BlockingQueue<std::unique_ptr<int>> moveOnlyQueue(1);
    assert(moveOnlyQueue.push(std::make_unique<int>(42)));
    std::unique_ptr<int> pointer;
    assert(moveOnlyQueue.pop(pointer));
    assert(*pointer == 42);

    exchange::queues::BlockingQueue<int> threadedQueue(16);
    std::vector<int> output;
    output.reserve(1000);

    std::thread producer([&]() {
        for (int i = 0; i < 1000; ++i) {
            assert(threadedQueue.push(i));
        }
        threadedQueue.close();
    });

    std::thread consumer([&]() {
        int item = 0;
        while (threadedQueue.pop(item)) {
            output.push_back(item);
        }
    });

    producer.join();
    consumer.join();

    assert(output.size() == 1000);
    for (int i = 0; i < 1000; ++i) {
        assert(output[static_cast<std::size_t>(i)] == i);
    }

    assert(threadedQueue.isClosed());
    assert(!threadedQueue.push(1001));

    exchange::queues::BlockingQueue<int> closedQueue(1);
    closedQueue.close();
    assert(!closedQueue.pop(value));

    return 0;
}

