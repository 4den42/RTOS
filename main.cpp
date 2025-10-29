#include <iostream>
#include <thread>
#include <vector>
#include "task.h"
#include "scheduler.h"

int main() {
    Task task1("task1", 5);
    Task task2("task2", 3);

    Scheduler scheduler;

    // Add tasks to scheduler
    scheduler.addTask(&task1);
    scheduler.addTask(&task2);

    // For simulation, run each task slice as an "interrupt"
    scheduler.addInterrupt(&task1);
    scheduler.addInterrupt(&task2);

    // Wait for all slices/threads to finish
    scheduler.runAllTasks();

    std::cout << "All tasks completed." << std::endl;
    return 0;
}
