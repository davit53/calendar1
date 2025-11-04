#pragma once

#include "task.h"
#include "task_manager.h"

#include <memory>

namespace smart_scheduler {

class TaskFactory {
public:
    virtual ~TaskFactory() = default;
};

class SimpleTaskFactory : public TaskFactory {
public:
    SimpleTaskFactory() = default;
};

class RecurringTaskFactory : public TaskFactory {
public:
    RecurringTaskFactory() = default;
};

class DelegatingTaskFactory : public TaskFactory {
public:
    DelegatingTaskFactory();
};

}  // namespace smart_scheduler
