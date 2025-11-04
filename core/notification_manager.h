#pragma once

#include "task.h"

#include <string>

namespace smart_scheduler {

class NotificationManager {
public:
    static NotificationManager& instance();

private:
    NotificationManager() = default;
};

}  // namespace smart_scheduler
