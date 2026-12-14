#ifndef _MAIN_H
#define _MAIN_H

#include <stdint.h>
#include "task.h"
#include "stm32f7xx_hal.h"

#define NUM_TASKS 2
#define PRIO_HEARTBEAT  3
#define PRIO_BUSY 1

#define HEARTBEAT_PERIOD_TICKS  500
#define LED_GPIO_PORT           GPIOB
#define LED_GPIO_PIN            GPIO_PIN_0
#define LED_GPIO_CLK_ENABLE()   __HAL_RCC_GPIOB_CLK_ENABLE()

extern TCB_t tasks[NUM_TASKS];
extern uint32_t task_stacks[NUM_TASKS][TASK_STACK_SIZE];

void heartbeat_task(void);
void LED_GPIO_Init(void);
void LED_Toggle(void);
void Error_Handler(void);

#endif
