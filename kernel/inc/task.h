#ifndef _TASK_H
#define _TASK_H

#include <stdint.h>

#define TASK_STACK_SIZE   256

typedef enum {
    TASK_READY = 0,
    TASK_BLOCKED,
    TASK_SLEEPING
} task_status_t;

typedef struct tcb {
    uint32_t *sp;
    struct tcb *next;
    task_status_t status;       
    uint32_t sleep_ticks;
    void *waiting_obj;
    uint8_t id;
    uint8_t priority;
    uint8_t base_priority;
}   TCB_t;



void task_create(TCB_t *tcb, uint8_t id, uint8_t priority, void (*task_func)(void), uint32_t *stack, uint32_t stack_size);
void task_exit_handler(void);


#endif
