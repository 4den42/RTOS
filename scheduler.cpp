#include "scheduler.h"
#include <iostream>
#include <chrono>

std::mutex Scheduler::cout_mutex;

void Scheduler::addTask(Task *task) {
    tasks.push_back(task);
}

void Scheduler::addInterrupt(Task *task) {
    // Run a single slice safely in a thread
    threads.emplace_back([task]() {
        task->runSlice();
    });
}

void Scheduler::runAllTasks() {
    // Launch all task threads
    for (auto &t : threads) {
        if (t.joinable()) t.join();
    }
}
