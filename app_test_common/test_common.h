#ifndef TEST_COMMON_H
#define TEST_COMMON_H

#include <stdint.h>
#include <stddef.h>
#include "stm32f7xx.h"
#include "task.h"
#include "port.h"
#include "sched.h"
#include "sync.h"
#include "queue.h"

_Static_assert(sizeof(TCB_t) == 24, "TCB_t merete valtozott");
_Static_assert(offsetof(TCB_t, status) == 8, "TCB_t.status offset valtozott");
_Static_assert(offsetof(TCB_t, priority) == 21, "TCB_t.priority offset valtozott");
_Static_assert(offsetof(TCB_t, base_priority) == 22, "TCB_t.base_priority offset valtozott");

#define TEST_TASKS(n) \
    TCB_t tasks[n]; \
    uint32_t task_stacks[n][TASK_STACK_SIZE] __attribute__((aligned(8)))

extern TCB_t tasks[];
extern uint32_t task_stacks[][TASK_STACK_SIZE];

static inline void test_add(uint8_t idx, uint8_t prio, void (*fn)(void))
{
    scheduler_add_task(&tasks[idx], idx + 1, prio, fn, task_stacks[idx], TASK_STACK_SIZE);
}

static inline void test_start(void)
{
    NVIC_SetPriority(PendSV_IRQn,  (1UL << __NVIC_PRIO_BITS) - 1UL);
    NVIC_SetPriority(SysTick_IRQn, (1UL << __NVIC_PRIO_BITS) - 1UL);
    SysTick_Config(SystemCoreClock / 1000);
    scheduler_start();
    while (1) { }
}

void Error_Handler(void) { __disable_irq(); while (1) { } }

#endif
