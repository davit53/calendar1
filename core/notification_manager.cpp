#include "notification_manager.h"

namespace smart_scheduler {

NotificationManager& NotificationManager::instance() {
    static NotificationManager instance;
    return instance;
}

}  // namespace smart_scheduler
