#include "thread_pool.h"

ThreadPool::ThreadPool(size_t worker_count, TaskQueue& queue)
    : queue_(queue),
      worker_count_(worker_count)
{
}

void ThreadPool::start()
{
    workers_.reserve(worker_count_);

    for (size_t i = 0; i < worker_count_; ++i) {
        workers_.emplace_back(
            &ThreadPool::worker_loop,
            this,
            i
        );
    }
}

void ThreadPool::worker_loop(size_t worker_id)
{
    Task task;

    while (queue_.pop(task)) {
        task.func();
    }
}

void ThreadPool::join()
{
    for (auto& worker : workers_) {
        if (worker.joinable()) {
            worker.join();
        }
    }
}

size_t ThreadPool::worker_count() const
{
    return worker_count_;
}
