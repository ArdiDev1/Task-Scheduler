#include "task.h"
#include "task_queue.h"
#include "thread_pool.h"

#include <iostream>

void example_task()
{
    // simulate work
    volatile int x = 0;
    for (int i = 0; i < 1'000'000; ++i) {
        x += i;
    }
}

int main()
{
    constexpr size_t NUM_WORKERS = 4;

    TaskQueue queue;

    ThreadPool pool(NUM_WORKERS, queue);
    pool.start();

    for (int i = 0; i < 10; ++i) {
        queue.push({
            i,
            "example",
            example_task
        });
    }

    queue.shutdown();
    pool.join();

    std::cout << "All tasks completed\n";
    return 0;
}
