#pragma once

#include "task.h"
#include "task_observer.h"

#include <memory>
#include <vector>

namespace smart_scheduler {

class TaskFactory;

class TaskManager {
public:
    TaskManager();

private:
    std::vector<Task> tasks_;
};

}  // namespace smart_scheduler
