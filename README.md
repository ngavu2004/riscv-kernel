# RISC-V Microkernel

A lightweight RISC-V kernel implementing user-mode execution, process and thread management, virtual memory, inter-process communication (IPC), timer-based scheduling, and multicore support.

## Kernel Components

| Component | Description | Source Files |
|---|---|---|
| Boot and Initialization | Initializes the machine, configures privilege modes, sets up kernel stacks, and starts kernel execution on each hart. | `boot.S`, `kernel_entry.S`, `kernel.c`, `boot.c` |
| Process Management | Maintains the process table, creates processes, tracks process states, and manages process address spaces. | `process.c`, `process.h` |
| Thread Management | Creates and manages threads, tracks thread states, and supports blocking and unblocking. | `thread.c`, `thread.h` |
| CPU Scheduling | Schedules runnable threads using per-hart ready queues. Supports cooperative yielding and timer-based preemption. | `process.c`, `timer.c`, `timer.h` |
| Context Switching | Saves and restores thread execution contexts, including registers and privilege state. | `context_switch.c`, `context_switch.h`, `restore_context_asm.S` |
| Trap and System Call Handling | Handles exceptions, timer interrupts, and user system calls such as print, send, receive, yield, and exit. | `trap.c`, `trap.S` |
| Memory Management | Implements a bitmap-based physical page allocator, Sv39 page tables, virtual-to-physical mappings, and shared memory mappings. | `memory_management.c`, `memory_management.h` |
| Executable Loading | Parses ELF files, validates headers, allocates memory for loadable segments, and maps them into user address spaces. | `elf.c`, `elf.h` |
| Inter-Process Communication | Implements message queues for communication between threads, including blocking and waking up threads. | `message.c`, `message.h` |
| UART Driver | Provides kernel console output and supports moving UART operations into a dedicated user-space process. | `uart.c`, `uart.h`, `user_programs/uart_user.c`, `user_programs/uart_entry.S` |
| Multicore Support | Maintains per-hart structures and scheduling queues, coordinates hart initialization, and enables concurrent execution. | `hart.c`, `hart.h` |
| Synchronization | Provides spinlocks and atomic operations to protect shared kernel resources across multiple harts. | `spinlock.h`, `memory_management.c`, `hart.c` |
| Hardware Protection | Configures physical memory protection (PMP) and privilege-level access restrictions. | `pmp.c`, `pmp.h`, `csr.h` |

## User-Space Programs

The kernel loads user programs as ELF executables and runs them in user mode.

- `user_programs/`: Contains sample user applications and the user-space UART driver.
- `experiment_monitor/`: Contains the memory monitoring experiment, including:
  - `monitor.c` and `monitor.S`: User-space monitoring program.
  - `observed_program.c` and `observed_program.S`: Program whose memory is monitored.
  - Corresponding linker scripts define each program's memory layout.

## Supporting Files

- `my_lib/`: Custom utility implementations and data structures used by the kernel.
- `kernel.ld`: Kernel linker script defining the kernel memory layout.
- `Makefile`: Builds the kernel and user-space ELF executables, embeds user programs into the kernel, and provides QEMU run and debug targets.

## Building and Running

Build the kernel:

```bash
make
```

Run using QEMU:

```bash
make run
```

Start QEMU in debug mode:

```bash
make debug
```

