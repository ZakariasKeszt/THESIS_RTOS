#include "../app_test_common/test_common.h"

TEST_TASKS(3);
volatile uint32_t h_count, s_count, t_count;

static void h(void) { while (1) { h_count++; task_delay(10); } }
static void s(void) { while (1) { s_count++; } }
static void t(void) { while (1) { t_count++; } }

int main(void)
{
    scheduler_init();
    test_add(0, 3, h);
    test_add(1, 2, s);
    test_add(2, 1, t);
    test_start();
}
