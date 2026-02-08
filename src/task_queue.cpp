#include "task_queue.h"

void TaskQueue::push(const Task& task)
{
    {
        std::lock_guard<std::mutex> lock(mutex_);
        queue_.push(task);
    }
    cv_.notify_one();
}

bool TaskQueue::pop(Task& out_task)
{
    std::unique_lock<std::mutex> lock(mutex_);

    cv_.wait(lock, [this] () {
        return !queue_.empty() || shutdown_;
    });

    if(queue_.empty()) {
        return false;
    }

    out_task = std::move(queue_.front());
    queue_.pop();
    return true;
}

bool TaskQueue::empty() 
{
    std::lock_guard<std::mutex> lock(mutex_);
    return queue_.empty();
}

void TaskQueue::shutdown()
{
    {
        std::lock_guard<std::mutex> lock(mutex_);
        shutdown_ = true;
    }

    cv_.notify_all();
}   
