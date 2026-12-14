#include "sched.h"
#include "port.h"
#include "task.h"
#include <stdint.h>
#include <stddef.h>
#include "stm32f7xx.h"

static TCB_t idle_tcb;
static uint32_t idle_stack[IDLE_STACK_SIZE] __attribute__((aligned(8)));

TCB_t *current_task = NULL;
TCB_t *next_task = NULL;

void scheduler_idle(){
    while(1) { __WFI(); }
}

void scheduler_init(){
    __disable_irq();

    task_create(&idle_tcb, 0, 0, scheduler_idle, idle_stack, IDLE_STACK_SIZE);
    idle_tcb.next = &idle_tcb;
}

void scheduler_start(){
    schedule();
    port_start_first_task(next_task);
}

void scheduler_add_task(TCB_t *tcb, uint8_t id, uint8_t priority, void (*task_func)(void), uint32_t *stack, uint32_t stack_size){
    task_create(tcb, id, priority, task_func, stack, stack_size);
    tcb->next = idle_tcb.next;
    idle_tcb.next = tcb;
    tcb->status = TASK_READY;
}

void schedule(){
    TCB_t *start = (current_task != NULL) ? current_task->next : idle_tcb.next;
    TCB_t *candidate = start;
    TCB_t *best = NULL;

    do {
        if(candidate != &idle_tcb && candidate->status == TASK_READY){
            if(best == NULL || candidate->priority > best->priority){
                best = candidate;
            }
        }
        candidate = candidate->next;
    } while(candidate != start);

    next_task = (best != NULL) ? best : &idle_tcb;
}

void scheduler_tick(void){
    TCB_t *t = &idle_tcb;

    do {
        if(t->status == TASK_SLEEPING){
            if(t->sleep_ticks > 0){
                t->sleep_ticks--;
            }
            if(t->sleep_ticks == 0){
                t->status = TASK_READY;
            }
        }
        t = t->next;
    } while(t != &idle_tcb);
}

void task_delay(uint32_t ticks){
    __disable_irq();

    if(ticks > 0){
        current_task->sleep_ticks = ticks;
        current_task->status = TASK_SLEEPING;
    }
    schedule();
    port_yield();

    __enable_irq();
}


void scheduler_block_current(void *obj){
    current_task->status = TASK_BLOCKED;
    current_task->waiting_obj = obj;
}

TCB_t *scheduler_wake_one(void *obj){
    TCB_t *t = &idle_tcb;
    TCB_t *best = NULL;

    do {
        if(t->status == TASK_BLOCKED && t->waiting_obj == obj){
            if(best == NULL || t->priority > best->priority){
                best = t;
            }
        }
        t = t->next;
    } while(t != &idle_tcb);

    if(best != NULL){
        best->status = TASK_READY;
        best->waiting_obj = NULL;
    }
    return best;
}

void scheduler_reschedule(void){
    if(current_task == NULL) return;

    schedule();
    if(next_task != current_task){
        port_yield();
    }
}
