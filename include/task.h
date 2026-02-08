#pragma once

#include <string>

struct Task {
    int id;
    std::string name;
    void (*func) ();
};

void compute_task();
void io_task();