#include "main.h"
#include "task.h"
#include "port.h"
#include "sched.h"
#include "sync.h"
#include "queue.h"
#include "stm32f7xx.h"
#include <stddef.h>

TCB_t tasks[NUM_TASKS];
uint32_t task_stacks[NUM_TASKS][TASK_STACK_SIZE] __attribute__((aligned(8)));

volatile uint32_t heartbeat_counter = 0;
volatile uint8_t  led_state = 0;

volatile uint32_t busy_counter = 0;
void busy_task(void) { while (1) { busy_counter++; } }

void LED_GPIO_Init(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    LED_GPIO_CLK_ENABLE();

    HAL_GPIO_WritePin(LED_GPIO_PORT, LED_GPIO_PIN, GPIO_PIN_RESET);

    GPIO_InitStruct.Pin   = LED_GPIO_PIN;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(LED_GPIO_PORT, &GPIO_InitStruct);

    led_state = 0;
}

void LED_Toggle(void) {
    led_state ^= 1;
    HAL_GPIO_WritePin(LED_GPIO_PORT, LED_GPIO_PIN, led_state ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void heartbeat_task(void) {
    while (1) {
        heartbeat_counter++;
        LED_Toggle();

        task_delay(HEARTBEAT_PERIOD_TICKS);
    }
}

int main(void) {
    LED_GPIO_Init();

    scheduler_init();

    scheduler_add_task(&tasks[0], 3, PRIO_HEARTBEAT, heartbeat_task, task_stacks[0], TASK_STACK_SIZE);
    scheduler_add_task(&tasks[1], 2, PRIO_BUSY, busy_task, task_stacks[1], TASK_STACK_SIZE);

    NVIC_SetPriority(PendSV_IRQn,  (1UL << __NVIC_PRIO_BITS) - 1UL);
    NVIC_SetPriority(SysTick_IRQn, (1UL << __NVIC_PRIO_BITS) - 1UL);
    SysTick_Config(SystemCoreClock / 1000);

    scheduler_start();

    while (1) { }
}


void Error_Handler(void) {
    __disable_irq();
    while (1) { }
}
