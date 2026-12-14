#ifndef _QUEUE_H
#define _QUEUE_H

#include <stdint.h>
#include "sync.h"

typedef struct {
    uint32_t *buffer;
    uint32_t capacity;
    uint32_t head;
    uint32_t tail;
    semaphore_t items;
    semaphore_t spaces;
} queue_t;

void queue_init(queue_t *q, uint32_t *buffer, uint32_t capacity);

void queue_send(queue_t *q, uint32_t item);
void queue_receive(queue_t *q, uint32_t *item);

int  queue_try_send(queue_t *q, uint32_t item);
int  queue_try_receive(queue_t *q, uint32_t *item);

#endif
