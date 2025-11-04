#pragma once

#include <vector>

namespace smart_scheduler {

class Task;

class TaskObserver {
public:
    virtual ~TaskObserver() = default;
    virtual void onTaskListChanged(const std::vector<const Task*>& tasks) = 0;
};

}  // namespace smart_scheduler

