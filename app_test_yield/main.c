#include "../app_test_common/test_common.h"

TEST_TASKS(3);
volatile uint32_t y_count[3];
volatile uint32_t y_same;
volatile uint32_t y_last = 0xFF;

static void body(uint32_t id)
{
    while (1) {
        __disable_irq();
        y_count[id]++;
        if (y_last == id) { y_same++; }
        y_last = id;
        __enable_irq();
        task_delay(0);
    }
}
static void t0(void) { body(0); }
static void t1(void) { body(1); }
static void t2(void) { body(2); }

int main(void)
{
    scheduler_init();
    test_add(0, 2, t0);
    test_add(1, 2, t1);
    test_add(2, 2, t2);
    test_start();
}
