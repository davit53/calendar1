#include <gmock/gmock-matchers.h>
#include <gtest/gtest.h>

#include <gmock/gmock.h>
#include "taskmanager.h"
#include "mockobserver.h"

using ::testing::Exactly;

/**
 * test for checking to see if observers are notified when adding tasks
 */
TEST(TaskManagerTest, AddTaskNotifiesObservers)
{

    int numberOfCalls = 1;

    TaskManager manager;
    mockobserver observer;

    manager.addObserver(&observer);

    //expect update() to be called at least once
    EXPECT_CALL(observer, update()).Times(Exactly(numberOfCalls));

    manager.addTask("Test Task", "Test task description");

}

TEST(TaskManagerTest, TaskCountIncreaseWhenAddedTask)
{

    TaskManager manager;
    int initialTaskCount;
    int finalTaskCount;

    initialTaskCount = manager.getTasks().size();
    manager.addTask("Test Task", "Description");

    finalTaskCount = initialTaskCount + 1;

    //check to see if the intial count was increased
    EXPECT_EQ(manager.getTasks().size(), finalTaskCount);

}
