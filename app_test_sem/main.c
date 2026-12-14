#include "../app_test_common/test_common.h"

TEST_TASKS(3);
semaphore_t sa, sb, scount;
volatile uint32_t given, woken_a, woken_b;
volatile uint32_t a_ok, a_bad, b_ok, b_bad, c_ok, c_bad;
volatile int32_t  ret_try_empty, ret_give1, ret_give2, ret_give_over, ret_try1, ret_try2, ret_try3;

static void waiter_a(void) { while (1) { sem_wait(&sa); woken_a++; } }
static void waiter_b(void) { while (1) { sem_wait(&sb); woken_b++; } }

static void giver(void)
{
    while (1) {
        if (given > 0) {
            if (woken_b == given) c_ok++; else c_bad++;
        }
        given++;
        sem_give(&sa);
        if (woken_a == given)     a_ok++; else a_bad++;
        sem_give(&sb);
        if (woken_b == given - 1) b_ok++; else b_bad++;
        task_delay(10);
    }
}

int main(void)
{
    scheduler_init();

    sem_init(&scount, 0, 2);
    ret_try_empty = sem_try_wait(&scount);
    ret_give1     = sem_give(&scount);
    ret_give2     = sem_give(&scount);
    ret_give_over = sem_give(&scount);
    ret_try1      = sem_try_wait(&scount);
    ret_try2      = sem_try_wait(&scount);
    ret_try3      = sem_try_wait(&scount);

    sem_init(&sa, 0, 1000);
    sem_init(&sb, 0, 1000);
    test_add(0, 3, waiter_a);
    test_add(1, 1, waiter_b);
    test_add(2, 2, giver);
    test_start();
}
