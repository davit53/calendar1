#pragma once

#include <string>
#include <vector>

namespace smart_scheduler {

enum class TaskPriority {
    Low,
    Medium,
    High
};

enum class RecurrencePattern {
    None,
    Daily,
    Weekly,
    Monthly
};

class Task {
public:
    Task();
    virtual ~Task() = default;

protected:
    int id_{0};
    std::string title_;
    std::string deadline_;
    TaskPriority priority_{TaskPriority::Medium};
};

class SimpleTask : public Task {
public:
    SimpleTask();
};

class RecurringTask : public Task {
public:
    RecurringTask();

private:
    RecurrencePattern recurrence_{RecurrencePattern::None};
};

using TaskList = std::vector<Task>;

}  // namespace smart_scheduler
