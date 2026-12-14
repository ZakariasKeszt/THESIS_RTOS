#include "../app_test_common/test_common.h"

TEST_TASKS(3);
volatile uint32_t called[3];
volatile uint32_t woke[3];

static void d1(void)   { called[0] = 1; task_delay(1);   woke[0]++; while (1) { task_delay(1000); } }
static void d10(void)  { called[1] = 1; task_delay(10);  woke[1]++; while (1) { task_delay(1000); } }
static void d100(void) { called[2] = 1; task_delay(100); woke[2]++; while (1) { task_delay(1000); } }

int main(void)
{
    scheduler_init();
    test_add(0, 2, d1);
    test_add(1, 2, d10);
    test_add(2, 2, d100);
    test_start();
}
