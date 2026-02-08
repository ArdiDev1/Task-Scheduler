#pragma once 

#include <string>

struct TaskStats {
    int id;
    std::string task_name;
    long long duration_ns;
};