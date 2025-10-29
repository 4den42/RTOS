#include "scheduler.h"
#include <algorithm>
#include <thread>
#include <chrono>
#include <iostream>

void Scheduler::addTask(Task* task) {
    tasks.push_back(task);
}

void Scheduler::addInterrupt(Task* interruptTask) {
    std::thread([this, interruptTask]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(500)); // interrupt after 500ms
        std::lock_guard<std::mutex> lock(mtx);
        std::cout << "Interrupt triggered: " << interruptTask->name << "\n";
        interruptTask->runSlice();
    }).detach();
}

void Scheduler::run() {
    while (true) {
        bool allFinished = true;

        // Sort tasks by priority descending
        std::sort(tasks.begin(), tasks.end(), [](Task* a, Task* b) { return a->priority > b->priority; });

        for (auto t : tasks) {
            if (t->state != FINISHED) {
                allFinished = false;
                {
                    std::lock_guard<std::mutex> lock(mtx);
                    t->runSlice(); // Run one time slice
                }
            }
        }

        if (allFinished) break;
    }
}
