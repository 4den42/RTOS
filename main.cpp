#include "task.h"
#include "scheduler.h"
#include "interrupts.h"
#include <iostream>
#include <mutex>

int main() {
    Scheduler scheduler;

    Task t1("task1", 1, [](){ std::cout << "task1 working...\n"; }, 5);
    Task t2("task2", 2, [](){ std::cout << "task2 working...\n"; }, 3);
    Task interruptTask("high_priority_interrupt", 3, [](){ std::cout << "interrupt task running!\n"; }, 2);

    scheduler.addTask(&t1);
    scheduler.addTask(&t2);

    // Schedule the interrupt
    scheduler.addInterrupt(&interruptTask);

    scheduler.run();

    std::cout << "All tasks completed.\n";
    return 0;
}
