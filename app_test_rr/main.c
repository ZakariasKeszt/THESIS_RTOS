#include "../app_test_common/test_common.h"

TEST_TASKS(3);
volatile uint32_t rr_count[3];

static void t0(void) { while (1) { rr_count[0]++; } }
static void t1(void) { while (1) { rr_count[1]++; } }
static void t2(void) { while (1) { rr_count[2]++; } }

int main(void)
{
    scheduler_init();
    test_add(0, 2, t0);
    test_add(1, 2, t1);
    test_add(2, 2, t2);
    test_start();
}
