#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>

#include "task.h"

class TaskQueue {
public:
    void push(const Task& task);
    bool pop(Task& out_task);
    bool empty();
    void shutdown();

private:
    std::queue<Task> queue_;
    std::mutex mutex_;
    std::condition_variable cv_;
    bool shutdown_ = false;
};