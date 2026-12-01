#include "uart.h"
#include "csr.h"
#include "timer.h"

#define SSIP_BIT (1ULL << 1)

typedef struct {
    uint64_t reg[32];
    uint64_t mepc;
    uint64_t mstatus;
} mthread_context_t;

__asm__(".p2align 2"); // Aligns to 2^2 = 4 bytes
void mtrap_handler(mthread_context_t* frame) {
    uart_put_debug("yo trap");
    mcause_value_t cause = read_mcause();

    uart_putstr_direct("Mstatus mpp bit: ");
    uart_puthex_direct(read_mpp());
    uart_putline("");

    uart_putstr_direct("Mtval: ");
    uart_puthex_direct(read_mtval());
    uart_putline("");

    uart_putstr_direct("Mepc: ");
    uart_puthex_direct(read_mepc());
    uart_putline("");

    uart_putstr_direct("Mcause interrupt bit: ");
    uart_puthex_direct(cause.interrupt_bit);
    uart_putstr_direct("\r\n");

    uart_putstr_direct("Mcause exception code:");
    uart_puthex_direct(cause.exception_code);
    uart_putstr_direct("\r\n");

    if (cause.interrupt_bit == 0) {
        switch (cause.exception_code) {
            case 0:
                uart_putstr_direct("Instruction address misaligned");
                uart_putstr_direct("\n");
                break;
            case 1:
                uart_putstr_direct("Instruction access fault");
                uart_putstr_direct("\n");
                break;
            case 2:
                uart_putline_direct("Illegal instruction");
                break;
            case 7:
                uart_putline_direct("Store/AMO access fault");
                break;
            case 8:
                uart_putline_direct("Environment call from U-Mode");
                break;
            case 9:
                frame->mepc += 4;
                uart_putline_direct("Environment call from S-mode");

                switch (frame->reg[17]) {
                    case 1:
                        uart_putline_direct("Clear machine interrupt bit");
                        disable_machine_interrupt();
                        break;
                }
                break;
        }
    } else {
        switch (cause.exception_code) {
            case 7:
                uart_putline_direct("Machine timer interrupt (MTIP)");
                timer_rearm();

                // set the supervisor software interrup pending bit
                __asm__ volatile("csrs mip, %0" :: "r"(SSIP_BIT) : "memory");
                return;
        }
    }

    uart_putline("Machine interrupt called.");
    write_mepc(frame->mepc);
    return;
}