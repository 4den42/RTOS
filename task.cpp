#include "task.h"
#include <iostream>
#include <thread>
#include <chrono>

std::mutex Task::cout_mutex;

Task::Task(const std::string &name, int slices) : name(name), slices(slices) {}

void Task::runSlice() {
    for (int i = 1; i <= slices; ++i) {
        {
            std::lock_guard<std::mutex> lock(cout_mutex);
            std::cout << "Task " << name << " running slice " << i << "/" << slices << std::endl;
            std::cout << name << " working..." << std::endl;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    {
        std::lock_guard<std::mutex> lock(cout_mutex);
        std::cout << "Task " << name << " finished." << std::endl;
    }
}

void Task::run() {
    runSlice();
}
