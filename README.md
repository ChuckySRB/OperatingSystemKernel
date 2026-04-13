# OS1 — Mini Operating System Kernel (RISC-V)

A small educational operating-system kernel for the **RISC-V 64** architecture, written in C, C++ and RISC-V assembly. It runs bare-metal under **QEMU's `virt` machine** (no BIOS), provides a tiny system-call interface, implements preemptive/cooperative threading, counting semaphores, a dynamic memory allocator and basic console I/O.

This project was produced as coursework for **Operativni Sistemi 1 (Operating Systems 1)** at the **School of Electrical Engineering, University of Belgrade (ETF)**, academic year 2021/2022. It is based on the course starter project, which in turn is derived from MIT's **xv6** teaching OS (see `LICENSE`).

---

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Project Structure](#project-structure)
- [Architecture](#architecture)
  - [Boot and Entry Point](#boot-and-entry-point)
  - [Trap / Interrupt Handling](#trap--interrupt-handling)
  - [System Calls (ABI)](#system-calls-abi)
  - [Threads & Scheduler](#threads--scheduler)
  - [Semaphores](#semaphores)
  - [Memory Allocator](#memory-allocator)
  - [Console I/O](#console-io)
- [Build and Run](#build-and-run)
- [Tests](#tests)
- [Course Assignments](#course-assignments)
- [License](#license)

---

## Overview

The kernel targets **`rv64ima`/`lp64`** and uses only the S-mode (Supervisor) privilege level exposed by QEMU's OpenSBI-less `-bios none` boot. User code and kernel code share the same address space; the separation is logical rather than physical (no virtual memory / MMU paging is implemented). The "user" side calls into the "kernel" side through the RISC-V `ecall` instruction — each syscall is dispatched by a function code placed in register `a0`, with arguments in `a1..a4` and the return value written back to `a0`.

The kernel is cooperatively-preemptive: timer interrupts (`scause = 0x8000…0001`) drive preemption, and the scheduler maintains a simple FIFO ready queue of `TCB` objects.

## Features

- Bare-metal RISC-V 64 (S-mode) kernel, loaded directly by QEMU at `0x80000000`.
- Unified trap/interrupt vector (`stvec`) with context save/restore in `trap.S`.
- System-call ABI reachable from both **C** (`h/syscall_c.h`) and **C++** (`h/syscall_cpp.hpp`).
- Cooperative + timer-driven thread scheduling.
- Counting semaphores with a blocked-thread waiting list.
- `mem_alloc` / `mem_free` with block splitting and coalescing of free fragments.
- Timed `thread_sleep` (tick-based).
- Console driver with interrupt-driven RX / polled TX through the UART.

## Project Structure

```
os_project_final/
├── Makefile                # Build rules (riscv64-*-gcc / g++ / ld, QEMU targets)
├── kernel.ld               # Linker script — entry _entry, load addr 0x80000000
├── .gdbinit.tmpl-riscv     # GDB template for remote debugging QEMU
├── LICENSE                 # MIT (xv6 / ETF derivative)
│
├── h/                      # Public kernel and syscall headers
│   ├── syscall_c.h         #   C-level syscall API (mem_alloc, thread_*, sem_*, …)
│   ├── syscall_cpp.hpp     #   C++ wrapper API (Thread, Semaphore, PeriodicThread, Console)
│   ├── kernel_c.h          #   Internal C ABI (_mem_alloc, _thread_*, _sem_*, …)
│   ├── kernel_thread.hpp   #   TCB (Thread Control Block), context struct
│   ├── kernel_scheduler.hpp#   Scheduler interface (get/put ready queue)
│   ├── kernel_semaphore.hpp#   Kernel-side Sem class + blocked-thread list
│   ├── mem_alloc.hpp       #   C++ MemoryAllocator wrapper & operators new/delete
│   ├── list.hpp            #   Intrusive/templated singly-linked list
│   ├── print.hpp           #   Kernel print helpers (printString / printInt)
│   ├── riscv.hpp           #   CSR helpers, trap entry declaration, bit masks
│   └── workers.hpp         #   Sample worker bodies used by old tests
│
├── src/                    # Kernel implementation
│   ├── main_cpp.cpp        #   Kernel `main()` — enables traps, spawns userMain thread
│   ├── userMain.cpp        #   User-side entry: selects which test to run
│   ├── riscv.cpp           #   Trap dispatcher (handleSupervisorTrap) & CSR helpers
│   ├── trap.S              #   Low-level trap vector: save x0..x31, call handler, sret
│   ├── contextSwitch.S     #   Saves/restores ra+sp between two TCB contexts
│   ├── registersUtil.S     #   Misc register utilities used by the C++ side
│   ├── lock.S              #   Atomic / critical-section primitives
│   ├── kernel_thread.cpp   #   TCB: create, yield, dispatch, thread_exit, wrapper
│   ├── kernel_scheduler.cpp#   FIFO ready-queue implementation
│   ├── kernel_semaphore.cpp#   Semaphore wait/signal, block/deblock, close
│   ├── kernel_c.c          #   The free-list memory allocator (_mem_alloc/_mem_free)
│   ├── mem_alloc.cpp       #   C++ glue: global operator new / delete → mem_alloc
│   ├── _new.cpp            #   Additional new/delete overloads
│   ├── thread.cpp          #   User-facing C++ Thread / PeriodicThread
│   ├── semaphore.cpp       #   User-facing C++ Semaphore
│   ├── syscall_c.c         #   User-side wrappers that issue `ecall` with a0..a4
│   ├── print.cpp           #   printString / printInt (polled UART)
│   ├── main.c              #   Legacy/commented-out early main (kept for history)
│   └── main_code.cpp       #   Older coroutine demo (kept commented for history)
│
├── lib/                    # Pre-compiled course-provided libraries
│   ├── hw.h / hw.lib       #   Hardware constants (HEAP_*, CONSOLE_*, PLIC claim/complete)
│   ├── console.h / .lib    #   UART / console_handler used by interrupt path
│   └── mem.h / .lib        #   Auxiliary memory helpers
│
├── test/                   # Self-contained tests used as the "user program"
│   ├── Threads_C_API_test.hpp
│   ├── Threads_CPP_API_test.hpp
│   ├── ConsumerProducer_C_API_test.h
│   ├── ConsumerProducer_CPP_Sync_API_test.hpp
│   ├── ConsumerProducer_CPP_API_test.hpp
│   ├── buffer.{hpp,cpp} / buffer_CPP_API.{hpp,cpp}
│   └── printing.{hpp,cpp}
│
├── build/                  # Object files, dependency files, listings (generated)
├── kernel                  # Final linked ELF image (generated)
└── kernel.asm              # Full disassembly produced by objdump (generated)
```

## Architecture

### Boot and Entry Point

- `kernel.ld` places `.entry_os` at physical `0x80000000` — the address QEMU's `-kernel` jumps to.
- The linker emits symbols `etext` and `end`; the allocator uses `HEAP_START_ADDR` / `HEAP_END_ADDR` (exported from the course library `hw.lib`) to carve out the heap.
- Early assembly sets up the stack, clears BSS, then transfers control to the C++ `main()` in `src/main_cpp.cpp`. `main()`:
  1. Installs the trap vector via `Riscv::interupt_enable()` (writes `stvec ← SupervisorTrap`).
  2. Allocates a stack and creates the `userMain` TCB.
  3. Runs the initial "idle/scheduler" thread and yields until `userMain` finishes.

### Trap / Interrupt Handling

Traps funnel through `trap.S : _ZN5Riscv14SupervisorTrapEv`, which:

1. Pushes `x0..x31` onto the kernel stack (256 bytes).
2. Calls `Riscv::handleSupervisorTrap()` in C++.
3. Restores the registers and issues `sret`.

`handleSupervisorTrap` (in `src/riscv.cpp`) reads `scause` and demultiplexes on:

| `scause` value          | Meaning                         | Action                                |
|-------------------------|---------------------------------|---------------------------------------|
| `0x08` / `0x09`         | Environment call (syscall)      | Dispatch on `a0` function code        |
| `0x8000…0001`           | Timer interrupt                 | Clear `SIP_SSIE`, drive time-slicing  |
| `0x8000…0009`           | External (PLIC → UART)          | `console_handler()`                   |
| `0x02`                  | Illegal instruction             | Print diagnostic                      |
| `0x05` / `0x07`         | Load/Store access fault         | Print diagnostic                      |

After a syscall the handler writes the return value with `wr_a0(ret)` and advances `sepc` by 4 (past the `ecall`).

### System Calls (ABI)

Each user-side stub in `src/syscall_c.c` loads a function code into `a0` and arguments into `a1..a4`, then executes `ecall`:

| Code   | Syscall             | Arguments                            | Notes                           |
|--------|---------------------|--------------------------------------|---------------------------------|
| `0x01` | `mem_alloc`         | `a1 = size (blocks)`                 | → pointer in `a0`               |
| `0x02` | `mem_free`          | `a1 = ptr`                           | → status in `a0`                |
| `0x11` | `thread_create`     | `a1 = &handle, a2 = body, a3 = arg, a4 = stack` |                      |
| `0x12` | `thread_exit`       | —                                    |                                 |
| `0x13` | `thread_dispatch`   | —                                    | Yield to scheduler              |
| `0x21` | `sem_open`          | `a1 = &handle, a2 = init`            |                                 |
| `0x22` | `sem_close`         | `a1 = handle`                        |                                 |
| `0x23` | `sem_wait`          | `a1 = handle`                        |                                 |
| `0x24` | `sem_signal`        | `a1 = handle`                        |                                 |
| `0x31` | `time_sleep`        | `a1 = ticks`                         |                                 |
| `0x41` | `getc`              | —                                    | → char in `a0`                  |
| `0x42` | `putc`              | `a1 = char`                          |                                 |
| `0x51` | `scheduler_put`     | `a1 = TCB*`                          | Internal helper                 |

The C API lives in `h/syscall_c.h`; the C++ façade (`Thread`, `Semaphore`, `PeriodicThread`, `Console`) lives in `h/syscall_cpp.hpp`.

### Threads & Scheduler

- `TCB` (Thread Control Block, `h/kernel_thread.hpp`) holds a body pointer, argument, stack pointer, a tiny `Context { ra, sp }`, and a finished flag.
- New threads are spawned with `TCB::createThread(body, arg, stack)`. `threadWrapper` calls `body(arg)`, marks the TCB finished and yields forever.
- `Scheduler` is a FIFO of ready TCBs (see `h/kernel_scheduler.hpp`); `yield()` puts the running TCB back on the queue and calls `contextSwitch`.
- `contextSwitch.S` swaps the two-register context between the outgoing and incoming TCB.
- Default stack size and time slice are defined in `lib/hw.h` (`DEFAULT_STACK_SIZE = 4096`, `DEFAULT_TIME_SLICE = 2`).

### Semaphores

`Sem` (in `h/kernel_semaphore.hpp` / `src/kernel_semaphore.cpp`) is a classic counting semaphore:

- `wait()` decrements `value`; if negative, the current `TCB::running` is pushed on `BlockedThreads` and the scheduler is invoked.
- `signal()` increments `value`; if there is a waiter, one is moved back to the ready queue.
- `close()` releases all blocked threads with an error code.

### Memory Allocator

`src/kernel_c.c` implements a first-fit, doubly-linked free-list allocator over the region `[HEAP_START_ADDR, HEAP_END_ADDR)` with a block size of `MEM_BLOCK_SIZE = 64` bytes:

- Allocations are rounded up to whole blocks; the size header is stored in the first block.
- Free coalesces with both the previous and next free segment where addresses are adjacent.
- Global `operator new` / `operator delete` (see `src/mem_alloc.cpp`) delegate to `mem_alloc` / `mem_free`.

### Console I/O

- `print.cpp` implements `printString` / `printInt` by polling the UART's TX status bit.
- Interactive reads go through `getc` / `putc` syscalls and the interrupt-driven RX path (`console_handler()` from `lib/console.lib`, wired through the PLIC).

## Build and Run

### Prerequisites

- A RISC-V toolchain with one of the prefixes probed by the Makefile:
  - `riscv64-unknown-elf-` (Newlib bare-metal)
  - `riscv64-linux-gnu-` or `riscv64-unknown-linux-gnu-`
- `qemu-system-riscv64`
- `make`, and optionally `gdb-multiarch` for source-level debugging.

On Windows the recommended setup is WSL2 (Ubuntu) or MSYS2 with the RISC-V cross toolchain installed.

### Build

```sh
make
```

This produces:

- `kernel` — the linked ELF image,
- `kernel.asm` — full `objdump --source` disassembly,
- `build/*.o`, `build/*.d`, `build/*.lst` — objects, dependencies and per-TU listings.

### Run under QEMU

```sh
make qemu
```

Equivalent to:

```sh
qemu-system-riscv64 -machine virt -bios none -kernel kernel -m 128M -smp 1 -nographic
```

Exit QEMU with `Ctrl-A X`.

### Debug with GDB

```sh
make qemu-gdb                         # terminal 1 — QEMU waits for gdb
gdb-multiarch kernel                  # terminal 2
(gdb) target remote localhost:<port>  # port printed by make
```

The Makefile also generates a `.gdbinit` from `.gdbinit.tmpl-riscv` with the right port substituted.

### Clean

```sh
make clean
```

## Tests

`src/userMain.cpp` is the user-space entry. Uncomment exactly one `#include` and the matching call to select a test scenario:

| Test                                         | What it exercises                                                  |
|----------------------------------------------|--------------------------------------------------------------------|
| `Threads_C_API_test`                         | Assignment 2 — C thread API, synchronous context switching         |
| `Threads_CPP_API_test`                       | Assignment 2 — C++ thread API, synchronous context switching       |
| `producerConsumer_C_API`                     | Assignment 3 — full C API incl. semaphores, synchronous switching  |
| `producerConsumer_CPP_Sync_API`              | Assignment 3 — C++ API with semaphores, synchronous switching      |
| `testSleeping`                               | `thread_sleep` test, C API                                         |
| `ConsumerProducerCPP::testConsumerProducer`  | Assignment 4 — C++ API with asynchronous (preemptive) switching    |

## Course Assignments

The project was delivered incrementally across four assignments:

1. **Assignment 1** — Dynamic memory allocator (`mem_alloc` / `mem_free`).
2. **Assignment 2** — Thread management + cooperative (synchronous) context switching, both C and C++ APIs.
3. **Assignment 3** — Counting semaphores + classic producer/consumer; full C and C++ APIs still on synchronous switching.
4. **Assignment 4** — Timer-driven (asynchronous) preemption, `thread_sleep`, console I/O on top of the interrupt path.

## License

Based on MIT's xv6 (© 2006–2019 Kaashoek, Morris, Cox, MIT) and the ETF course fork (© 2022 Zivojin Sustran, University of Belgrade). See [`LICENSE`](./LICENSE) for the full MIT text.

Course-specific modifications and this implementation were written by me as part of the Operating Systems 1 course at the School of Electrical Engineering, University of Belgrade, 2022.
