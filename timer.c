#include "csr.h"
#include "timer.h"
#include "hart.h"
#include "platform.h"
#include "uart.h"

static uint64_t next_deadline[MAX_HART_NUM];

uint64_t timer_now(void)
{
    #if defined(PLATFORM_FPGA)
        return *(volatile uint64_t *)(FPGA_ACLINT_SWI + 0xbff8UL);
    #elif defined(PLATFORM_QEMU)
        uint64_t time;
        __asm__ volatile("csrr %0, time" : "=r"(time));
        return time;
    #else
    #error "Unsupported platform"
    #endif
}

static void timer_set_deadline(uint64_t hart_id, uint64_t deadline)
{
    #if defined(PLATFORM_QEMU)
        write_stimecmp(deadline);
    #elif defined(PLATFORM_FPGA)
        uart_putline_direct("Set deadline fpga.");
        volatile uint64_t *mtimecmp =
            (volatile uint64_t *)(FPGA_ACLINT_MTIMER + 8 * hart_id);
        *mtimecmp = deadline;
    #else
    #error "Unsupported platform"
    #endif
}

void timer_init(void)
{
    uint64_t hart_id = current_hart()->hart_id;

    next_deadline[hart_id] = timer_now() + TIMER_SLICE;
    timer_set_deadline(hart_id, next_deadline[hart_id]);
    enable_timer_supervisor_interrupt();
}

void timer_rearm(void)
{
    uart_putline("Timer rearm");
    uint64_t hart_id = current_hart()->hart_id;
    uint64_t now = timer_now();
    next_deadline[hart_id] += TIMER_SLICE;
    
    if (next_deadline[hart_id] <= now) {
        next_deadline[hart_id] = now + TIMER_SLICE;
    } else {
        next_deadline[hart_id] += TIMER_SLICE;
    }

    timer_set_deadline(hart_id, next_deadline[hart_id]);
}
