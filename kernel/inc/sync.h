#ifndef _SYNC_H
#define _SYNC_H

#include <stdint.h>
#include "task.h"

typedef struct {
    uint32_t count;
    uint32_t max_count;
} semaphore_t;

typedef struct {
    uint8_t locked;
    TCB_t *owner;
} mutex_t;

void sem_init(semaphore_t *sem, uint32_t initial_count, uint32_t max_count);
void sem_wait(semaphore_t *sem);
int  sem_try_wait(semaphore_t *sem);
int  sem_give(semaphore_t *sem);

void mutex_init(mutex_t *mtx);
void mutex_lock(mutex_t *mtx);
int  mutex_unlock(mutex_t *mtx);

#endif
