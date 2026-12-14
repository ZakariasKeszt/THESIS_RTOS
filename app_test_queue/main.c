#include "../app_test_common/test_common.h"

TEST_TASKS(4);
queue_t qa, qb, qc;
uint32_t buf_a[4], buf_b[4], buf_c[2];

volatile uint32_t rx_a_count, rx_a_err, rx_b_count, rx_b_err, sent_a, sent_b;
volatile int32_t  ret_recv_empty, ret_send1, ret_send2, ret_send_full, ret_recv1, ret_recv2, ret_recv3;
volatile uint32_t val_recv1, val_recv2;

static void ca(void)
{
    uint32_t v;
    while (1) {
        queue_receive(&qa, &v);
        if (v != rx_a_count + 1) { rx_a_err++; }
        rx_a_count++;
    }
}

static void pa(void)
{
    uint32_t i;
    task_delay(10);
    for (i = 1; i <= 20; i++) { queue_send(&qa, i); sent_a = i; task_delay(1); }
    while (1) { task_delay(1000); }
}

static void pb(void)
{
    uint32_t i;
    for (i = 1; i <= 8; i++) { queue_send(&qb, i); sent_b = i; }
    while (1) { task_delay(1000); }
}

static void cb(void)
{
    uint32_t v;
    task_delay(50);
    while (1) {
        queue_receive(&qb, &v);
        if (v != rx_b_count + 1) { rx_b_err++; }
        rx_b_count++;
    }
}

int main(void)
{
    uint32_t v;
    scheduler_init();

    queue_init(&qc, buf_c, 2);
    ret_recv_empty = queue_try_receive(&qc, &v);
    ret_send1      = queue_try_send(&qc, 11);
    ret_send2      = queue_try_send(&qc, 22);
    ret_send_full  = queue_try_send(&qc, 33);
    ret_recv1      = queue_try_receive(&qc, &v);   val_recv1 = v;
    ret_recv2      = queue_try_receive(&qc, &v);   val_recv2 = v;
    ret_recv3      = queue_try_receive(&qc, &v);

    queue_init(&qa, buf_a, 4);
    queue_init(&qb, buf_b, 4);
    test_add(0, 3, ca);
    test_add(1, 2, pa);
    test_add(2, 2, pb);
    test_add(3, 1, cb);
    test_start();
}
