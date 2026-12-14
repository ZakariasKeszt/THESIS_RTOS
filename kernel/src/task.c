#include "task.h"
#include "stm32f7xx.h"
#include <stddef.h>


void task_create(TCB_t *tcb, uint8_t id, uint8_t priority, void (*task_func)(void), uint32_t *stack, uint32_t stack_size){
    uint32_t *sp = stack + stack_size;
    *(--sp) = 0x01000000;
    *(--sp) = (uint32_t)task_func;
    *(--sp) = (uint32_t)task_exit_handler;
    *(--sp) = 0x12121212;
    *(--sp) = 0x03030303;
    *(--sp) = 0x02020202;
    *(--sp) = 0x01010101;
    *(--sp) = 0x00000000;

    *(--sp) = 0x11111111;
    *(--sp) = 0x10101010;
    *(--sp) = 0x09090909;
    *(--sp) = 0x08080808;
    *(--sp) = 0x07070707;
    *(--sp) = 0x06060606;
    *(--sp) = 0x05050505;
    *(--sp) = 0x04040404;
    tcb->sp = sp;
    

    tcb->status = TASK_READY;
    tcb->sleep_ticks = 0;
    tcb->waiting_obj = NULL;
    tcb->id = id;
    tcb->priority = priority;
    tcb->base_priority = priority;
    tcb->next = NULL;
}

void task_exit_handler(void){
    __disable_irq();
    while(1) { __NOP(); }
}
