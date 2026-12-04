# RISC-V Kernel

A lightweight RISC-V kernel implementing user-mode monitoring, process and thread management, virtual memory, inter-process communication, timer-based scheduling, and multicore support.

## Kernel Components

| Component | Files |
|---|---|
| Boot and Initialization | `boot.S`, `kernel_entry.S`, `kernel.c`, `boot.c` |
| Process Management | `process.c`, `process.h` |
| Thread Management | `thread.c`, `thread.h` |
| CPU Scheduling | `process.c`, `timer.c`, `timer.h` |
| Context Switching | `context_switch.c`, `context_switch.h`, `restore_context_asm.S` |
| Trap and System Call Handling | `trap.c`, `trap.S` |
| Memory Management | `memory_management.c`, `memory_management.h` |
| Executable Loading | `elf.c`, `elf.h` |
| Inter-Process Communication (IPC) | `message.c`, `message.h` |
| UART Driver | `uart.c`, `uart.h`, `user_programs/uart_user.c`, `user_programs/uart_entry.S` |
| Multicore Support | `hart.c`, `hart.h` |
| Synchronization | `spinlock.h`, `memory_management.c`, `hart.c` |
| Hardware Protection | `pmp.c`, `pmp.h`, `csr.h` |

## User-space programs

- `user_programs/`: Example user programs and the user-space UART driver
- `experiment_monitor/`: User-space memory monitoring experiment, including the observed program and monitor.

## Other files

- `my_lib/`: Supporting library code.
- `kernel.ld`: Kernel linker script.
- `Makefile`: Build, run, and debug targets.

## Build and run on QEMU

```bash
# Build the kernel and user programs
make

# Run with QEMU (2 harts)
make run

# Start QEMU in debug mode
make debug
```

## Build and Run on FPGA

This is the memory layout of the FPGA I used:
```
static const MemMapEntry cordon_memmap[] = {
    [CORDON_MROM]     = { 0x00001000,    0x0f000 }, /* reset vector ROM /
    [CORDON_BRAM]     = { 0x00000000,   0x40000 }, / 256 KB on-chip SRAM /
    [CORDON_UART]     = { 0x000C0000,    0x1000 }, / custom UART /
    [CORDON_NMU_D]    = { 0x000C1000,    0x2000 }, / D-side NMU + LED /
    [CORDON_NMU_I]    = { 0x000C3000,    0x2000 }, / I-side NMU /
    [CORDON_DMAGUARD] = { 0x000C5000,    0x1000 }, / DMA guard /
    [CORDON_SW_INTR]  = { 0x02000000,    0x4000 }, / ACLINT SWI (MSIP) /
    [CORDON_CLINT]    = { 0x02004000,    0x8000 }, / ACLINT MTIMER /
    [CORDON_FLASH]    = { 0x30000000, 0x10000000 }, / NOR Flash /
    [CORDON_PLIC]     = { 0x0C000000,  0x600000 }, / PLIC /
    [CORDON_VIRTIO]   = { 0x10001000,    0x1000 }, / per transport /
    [CORDON_DRAM]     = { 0x40000000,        0x0 }, / DDR3 (size from -m) */
};
```

```bash
# Build the kernel and user programs
make PLATFORM=fpga

# Run with FPGA (1 harts)
make run
```