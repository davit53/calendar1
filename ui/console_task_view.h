#pragma once

#include "core/task_observer.h"

#include <string>

namespace smart_scheduler {

class ConsoleTaskView : public TaskObserver {
public:
    ConsoleTaskView() = default;

    void onTaskListChanged(const std::vector<const Task*>& tasks) override;
};

}  // namespace smart_scheduler
