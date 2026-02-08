#include "task.h"

void compute_task() 
{
    volatile int sum = 0;
    for (size_t i = 0; i < 2000000; i++)
    {
        sum += i;
    }
}

void io_task() {
    for(int i = 0; i < 300000000; i++) {   
    }
}