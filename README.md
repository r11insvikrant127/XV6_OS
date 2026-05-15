# XV6 System Call Monitoring Project

## Overview
This project implements a custom system call `roll1108` in the XV6 operating system.

The system tracks:
- total system calls
- minute-wise syscall statistics
- hourly average syscall counts

## Features
- Custom syscall integration
- Kernel-level syscall tracking
- Timer interrupt based statistics
- Logging to file
- Average computation

## Modified Files
- syscall.c
- syscall.h
- sysproc.c
- trap.c
- defs.h
- user.h
- usys.S
- Makefile

## Test Program
- test_roll1108.c

## Build and Run

```bash
make clean
make
make qemu
```

Inside XV6 shell:

```bash
test_roll1108
```

## Output

- Minute-wise syscall statistics
- Hourly average calculation
- Generates `logdata.txt`
