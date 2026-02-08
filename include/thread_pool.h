#pragma once

#include <vector>
#include <thread>
#include <cstddef>

#include "task_queue.h"

class ThreadPool
{
public:
    ThreadPool(size_t worker_count, TaskQueue &queue);
    size_t worker_count() const;
    
    void start();
    void join();
    
private:
    void worker_loop(size_t worker_id);

    std::vector<std::thread> workers_;
    TaskQueue& queue_;
    size_t worker_count_;
};