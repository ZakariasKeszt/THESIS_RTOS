#include "../app_test_common/test_common.h"

TEST_TASKS(1);
volatile uint32_t called;
volatile uint32_t woke;

static void phase_task(void)
{
    while (SysTick->VAL > 1600) { }
    called = 1;
    task_delay(10);
    woke++;
    while (1) { task_delay(1000); }
}

int main(void)
{
    scheduler_init();
    test_add(0, 2, phase_task);
    test_start();
}
