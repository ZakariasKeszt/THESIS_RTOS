#include "../app_test_common/test_common.h"

TEST_TASKS(3);

#ifdef USE_SEM
static semaphore_t lock;
#define LOCK_INIT()  sem_init(&lock, 1, 1)
#define LOCK()       sem_wait(&lock)
#define UNLOCK()     sem_give(&lock)
#else
static mutex_t lock;
#define LOCK_INIT()  mutex_init(&lock)
#define LOCK()       mutex_lock(&lock)
#define UNLOCK()     mutex_unlock(&lock)
#endif

volatile uint32_t l_count, m_count, h_waiting, h_got, l_done;
volatile uint32_t m_before, m_after;
volatile uint32_t l_prio_seen, l_prio_after;
volatile int32_t  ret_foreign_unlock;

static void l_task(void)
{
    uint32_t i;
    LOCK();
    while (!h_waiting) { l_count++; }
    for (i = 0; i < 20000; i++) { l_count++; l_prio_seen = tasks[0].priority; }
    UNLOCK();
    l_prio_after = tasks[0].priority;
    l_done = 1;
    while (1) { task_delay(1000); }
}

static void m_task(void)
{
    task_delay(10);
    while (1) { m_count++; }
}

static void h_task(void)
{
    task_delay(20);
    m_before = m_count;
    h_waiting = 1;
#ifndef USE_SEM
    ret_foreign_unlock = mutex_unlock(&lock);
#endif
    LOCK();
    m_after = m_count;
    h_got = 1;
    UNLOCK();
    while (1) { task_delay(1000); }
}

int main(void)
{
    scheduler_init();
    LOCK_INIT();
    test_add(0, 1, l_task);
    test_add(1, 2, m_task);
    test_add(2, 3, h_task);
    test_start();
}
