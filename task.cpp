#include "task.h"
#include <iostream>
#include <thread>
#include <chrono>

Task::Task(std::string n, int p, std::function<void()> f, int slices)
    : name(n), priority(p), func(f), state(READY), totalSlices(slices), remainingSlices(slices), currentSlice(0) {}

void Task::runSlice() {
    if (state == FINISHED) return;

    state = RUNNING;
    std::cout << "Task " << name << " running slice " << currentSlice + 1 << "/" << totalSlices << "\n";

    func(); // Simulate work for this slice
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    currentSlice++;
    remainingSlices--;

    if (remainingSlices <= 0) {
        state = FINISHED;
        std::cout << "Task " << name << " finished.\n";
    } else {
        state = READY;
    }
}
