#ifndef TASK_H
#define TASK_H

#include <functional>
#include <string>
#include <atomic>

enum TaskState { READY, RUNNING, WAITING, FINISHED };

class Task {
public:
    Task(std::string name, int priority, std::function<void()> func, int timeSlices);
    void runSlice(); // Run a small slice of the task
    std::string name;
    int priority;
    TaskState state;
    int remainingSlices;

private:
    std::function<void()> func;
    int totalSlices;
    int currentSlice;
};

#endif
