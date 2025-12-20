#include <gmock/gmock-matchers.h>
#include <gtest/gtest.h>
#include "notificationmanager.h"


TEST(NotificationManagerTest, SingletonReturnsSameInstance)
{
    NotificationManager& n1 = NotificationManager::instance();
    NotificationManager& n2 = NotificationManager::instance();


    EXPECT_EQ(&n1, &n2);
}

//check to see if notificationManager
TEST(NotificationManagerTest, InstanceNullIsFalse)
{

    NotificationManager& manager = NotificationManager::instance();
    EXPECT_NE(&manager, nullptr);

}
