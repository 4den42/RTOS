#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "task.h"
#include <vector>
#include <mutex>

class Scheduler {
public:
    void addTask(Task* task);
    void run();
    void addInterrupt(Task* interruptTask);

private:
    std::vector<Task*> tasks;
    std::mutex mtx;
};

#endif
