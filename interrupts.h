#ifndef INTERRUPTS_H
#define INTERRUPTS_H

#include "task.h"
#include <thread>
#include <iostream>
#include <mutex>

void simulateInterrupt(int delayMs, Task* interruptTask, std::mutex& mtx) {
    std::thread([delayMs, interruptTask, &mtx]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));
        std::lock_guard<std::mutex> lock(mtx);
        std::cout << "Interrupt triggered: " << interruptTask->name << "\n";
        interruptTask->runSlice();
    }).detach();
}

#endif
