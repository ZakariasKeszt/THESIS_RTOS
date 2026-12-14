#include "queue.h"
#include "stm32f7xx.h"


void queue_init(queue_t *q, uint32_t *buffer, uint32_t capacity){
    q->buffer = buffer;
    q->capacity = capacity;
    q->head = 0;
    q->tail = 0;
    sem_init(&q->items, 0, capacity);
    sem_init(&q->spaces, capacity, capacity);
}

static void queue_put(queue_t *q, uint32_t item){
    __disable_irq();
    q->buffer[q->tail] = item;
    q->tail = (q->tail + 1) % q->capacity;
    __enable_irq();
}

static void queue_get(queue_t *q, uint32_t *item){
    __disable_irq();
    *item = q->buffer[q->head];
    q->head = (q->head + 1) % q->capacity;
    __enable_irq();
}

void queue_send(queue_t *q, uint32_t item){
    sem_wait(&q->spaces);
    queue_put(q, item);
    sem_give(&q->items);
}

void queue_receive(queue_t *q, uint32_t *item){
    sem_wait(&q->items);
    queue_get(q, item);
    sem_give(&q->spaces);
}

int queue_try_send(queue_t *q, uint32_t item){
    if(sem_try_wait(&q->spaces) != 0){
        return -1;
    }
    queue_put(q, item);
    sem_give(&q->items);
    return 0;
}

int queue_try_receive(queue_t *q, uint32_t *item){
    if(sem_try_wait(&q->items) != 0){
        return -1;
    }
    queue_get(q, item);
    sem_give(&q->spaces);
    return 0;
}
