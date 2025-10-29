#ifndef TASK_H
#define TASK_H

#include <string>
#include <mutex>

class Task {
public:
    Task(const std::string &name, int slices);
    void runSlice();
    void run();

private:
    std::string name;
    int slices;
    static std::mutex cout_mutex; // thread-safe output
};

#endif // TASK_H
