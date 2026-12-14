#include "../app_test_common/test_common.h"

#define SLAVE_ADDR   1
#define NREGS        8
#define FRAME_MAX    64
#define SILENCE_TICKS 3

TEST_TASKS(4);

static mutex_t     reg_mutex;
volatile uint16_t  regs[NREGS] = { 0, 0, 0x1234, 0xABCD, 0, 0, 0, 0 };

static queue_t     rx_queue;
static uint32_t    rx_queue_buf[32];
static semaphore_t frame_sem;
static uint8_t     frame[FRAME_MAX];
static uint32_t    frame_len;

volatile uint32_t rx_bytes, rx_overflow, frames_ok, crc_errors, frames_ignored, exceptions_sent, responses_sent;
volatile uint32_t sensor_count, heartbeat_counter;

static uint32_t ram_vectors[16 + 48] __attribute__((aligned(512)));
void USART3_IRQHandler(void);

static uint16_t crc16(const uint8_t *p, uint32_t n)
{
    uint16_t crc = 0xFFFF;
    while (n--) {
        crc ^= *p++;
        for (int i = 0; i < 8; i++) { crc = (crc & 1) ? (crc >> 1) ^ 0xA001 : crc >> 1; }
    }
    return crc;
}

static void uart_init(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_USART3EN;
    USART3->BRR = SystemCoreClock / 115200;
    USART3->CR1 = USART_CR1_UE | USART_CR1_RE | USART_CR1_TE | USART_CR1_RXNEIE;
    NVIC_SetPriority(USART3_IRQn, 0);              /* magasabb, mint a PendSV/SysTick */
    NVIC_EnableIRQ(USART3_IRQn);
}

static void uart_send(const uint8_t *p, uint32_t n)
{
    while (n--) {
        while (!(USART3->ISR & USART_ISR_TXE)) { }
        USART3->TDR = *p++;
    }
}

void USART3_IRQHandler(void)
{
    if (USART3->ISR & USART_ISR_RXNE) {
        uint32_t b = USART3->RDR & 0xFF;
        rx_bytes++;
        if (queue_try_send(&rx_queue, b) != 0) { rx_overflow++; }
    }
}

static void send_response(uint8_t *buf, uint32_t len)
{
    uint16_t crc = crc16(buf, len);
    buf[len++] = crc & 0xFF;
    buf[len++] = crc >> 8;
    uart_send(buf, len);
    responses_sent++;
}

static void send_exception(uint8_t fc, uint8_t code)
{
    uint8_t r[5] = { SLAVE_ADDR, (uint8_t)(fc | 0x80), code, 0, 0 };
    exceptions_sent++;
    send_response(r, 3);
}

static void handle_frame(const uint8_t *f, uint32_t n)
{
    uint8_t  resp[FRAME_MAX];
    uint16_t addr, val;

    if (n < 4) { crc_errors++; return; }
    if (crc16(f, n - 2) != (uint16_t)(f[n - 2] | (f[n - 1] << 8))) { crc_errors++; return; }
    if (f[0] != SLAVE_ADDR) { frames_ignored++; return; }
    frames_ok++;

    addr = (uint16_t)((f[2] << 8) | f[3]);
    val  = (uint16_t)((f[4] << 8) | f[5]);

    switch (f[1]) {
    case 0x03:
        if (n != 8 || val < 1 || val > 125) { send_exception(0x03, 3); return; }
        if (addr + val > NREGS)             { send_exception(0x03, 2); return; }
        resp[0] = SLAVE_ADDR; resp[1] = 0x03; resp[2] = (uint8_t)(2 * val);
        mutex_lock(&reg_mutex);
        for (uint16_t i = 0; i < val; i++) {
            resp[3 + 2 * i] = regs[addr + i] >> 8;
            resp[4 + 2 * i] = regs[addr + i] & 0xFF;
        }
        mutex_unlock(&reg_mutex);
        send_response(resp, 3 + 2 * val);
        break;
    case 0x06:
        if (n != 8)         { send_exception(0x06, 3); return; }
        if (addr >= NREGS)  { send_exception(0x06, 2); return; }
        mutex_lock(&reg_mutex);
        regs[addr] = val;
        mutex_unlock(&reg_mutex);
        for (uint32_t i = 0; i < 6; i++) { resp[i] = f[i]; }
        send_response(resp, 6);
        break;
    default:
        send_exception(f[1], 1);
        break;
    }
}


static void uart_task(void)
{
    uint8_t  buf[FRAME_MAX];
    uint32_t len = 0, silent = 0, b;

    while (1) {
        while (queue_try_receive(&rx_queue, &b) == 0) {
            if (len < FRAME_MAX) { buf[len++] = (uint8_t)b; }
            silent = 0;
        }
        if (len > 0 && ++silent >= SILENCE_TICKS) {
            for (uint32_t i = 0; i < len; i++) { frame[i] = buf[i]; }
            frame_len = len;
            len = 0; silent = 0;
            sem_give(&frame_sem);
        }
        task_delay(1);
    }
}

static void modbus_task(void)
{
    while (1) {
        sem_wait(&frame_sem);
        handle_frame(frame, frame_len);
    }
}

static void sensor_task(void)
{
    while (1) {
        mutex_lock(&reg_mutex);
        sensor_count++;
        regs[0] = (uint16_t)(200 + sensor_count);
        mutex_unlock(&reg_mutex);
        task_delay(100);
    }
}

static void heartbeat_task(void)
{
    while (1) {
        heartbeat_counter++;
        task_delay(500);
    }
}

int main(void)
{
    scheduler_init();

    for (int i = 0; i < 16; i++) { ram_vectors[i] = ((uint32_t *)0x08000000)[i]; }
    ram_vectors[16 + USART3_IRQn] = (uint32_t)USART3_IRQHandler;
    SCB->VTOR = (uint32_t)ram_vectors;

    mutex_init(&reg_mutex);
    queue_init(&rx_queue, rx_queue_buf, 32);
    sem_init(&frame_sem, 0, 1);
    uart_init();

    test_add(0, 4, modbus_task);
    test_add(1, 3, uart_task);
    test_add(2, 2, sensor_task);
    test_add(3, 1, heartbeat_task);
    test_start();
}