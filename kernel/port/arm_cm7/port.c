#include "task.h"
#include "stm32f7xx.h"
#include "sched.h"
#include <stddef.h>



void port_yield(){
    SCB->ICSR |= SCB_ICSR_PENDSVSET_Msk;
}

void port_start_first_task(TCB_t *first){
    next_task = first;
    __set_CONTROL(0x00);
    __ISB();
    port_yield();

    __enable_irq();
    while(1) {}
}

void SysTick_Handler(void){
    if(current_task == NULL) return;

    scheduler_tick();
    schedule();
    if(next_task != current_task){
        port_yield();
    }
}
