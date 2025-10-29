#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "task.h"
#include <vector>
#include <thread>
#include <mutex>

class Scheduler {
public:
    void addTask(Task *task);
    void addInterrupt(Task *task);
    void runAllTasks();

private:
    std::vector<Task*> tasks;
    std::vector<std::thread> threads;
    static std::mutex cout_mutex;
};

#endif // SCHEDULER_H
