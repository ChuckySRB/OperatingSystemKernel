//
// Created by os on 9/8/22.
//

#include "../h/syscall_c.h"


void* mem_alloc (size_t size) {
    uint64 ret, addr = 0x01;
    size_t size_block = (size+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE;
    __asm__ volatile ("mv a1, %0" : : "r" (size_block));
    __asm__ volatile ("mv a0, %0" : : "r" (addr));
    __asm__ volatile ("ecall");
    __asm__ volatile ("mv %0, a0" : "=r" (ret));
    return (void*)ret;
}

int mem_free (void* addres){
    uint64 ret, addr = 0x02;
    __asm__ volatile ("mv a1, %0" : : "r" (addres));
    __asm__ volatile ("mv a0, %0" : : "r" (addr));
    __asm__ volatile ("ecall");
    __asm__ volatile ("mv %0, a0" : "=r" (ret));
    return (int)ret;
}


int thread_create (thread_t* handle, void(*start_routine)(void*), void* arg){
    uint64 ret, addr = 0x11;
    uint64* stack = (uint64*)mem_alloc(DEFAULT_STACK_SIZE);
    if (stack == 0) return -1;
    __asm__ volatile ("mv a4, %0" : : "r" (stack));
    __asm__ volatile ("mv a3, %0" : : "r" (arg));
    __asm__ volatile ("mv a2, %0" : : "r" (start_routine));
    __asm__ volatile ("mv a1, %0" : : "r" (handle));
    __asm__ volatile ("mv a0, %0" : : "r" (addr));
    __asm__ volatile ("ecall");
    __asm__ volatile ("mv %0, a0" : "=r" (ret));
    return (int)ret;
}
int thread_exit (){
    uint64 ret, addr = 0x12;
    __asm__ volatile ("mv a0, %0" : : "r" (addr));
    __asm__ volatile ("ecall");
    __asm__ volatile ("mv %0, a0" : "=r" (ret));
    return (int)ret;
}
void thread_dispatch(){
    uint64 addr = 0x13;
    __asm__ volatile ("mv a0, %0" : : "r" (addr));
    __asm__ volatile ("ecall");
}


int sem_open (sem_t* handle, unsigned init){
    uint64 ret, addr = 0x21;
    __asm__ volatile ("mv a2, %0" : : "r" (init));
    __asm__ volatile ("mv a1, %0" : : "r" (handle));
    __asm__ volatile ("mv a0, %0" : : "r" (addr));
    __asm__ volatile ("ecall");
    __asm__ volatile ("mv %0, a0" : "=r" (ret));
    return (int)ret;
}
int sem_close (sem_t handle){
    uint64 ret, addr = 0x22;
    __asm__ volatile ("mv a1, %0" : : "r" (handle));
    __asm__ volatile ("mv a0, %0" : : "r" (addr));
    __asm__ volatile ("ecall");
    __asm__ volatile ("mv %0, a0" : "=r" (ret));
    return (int)ret;
}
int sem_wait (sem_t id){
    uint64 ret, addr = 0x23;
    __asm__ volatile ("mv a1, %0" : : "r" (id));
    __asm__ volatile ("mv a0, %0" : : "r" (addr));
    __asm__ volatile ("ecall");
    __asm__ volatile ("mv %0, a0" : "=r" (ret));
    return (int)ret;
}
int sem_signal (sem_t id){
    uint64 ret, addr = 0x24;
    __asm__ volatile ("mv a1, %0" : : "r" (id));
    __asm__ volatile ("mv a0, %0" : : "r" (addr));
    __asm__ volatile ("ecall");
    __asm__ volatile ("mv %0, a0" : "=r" (ret));
    return (int)ret;
}


int time_sleep (time_t time){
    uint64 ret, addr = 0x31;
    __asm__ volatile ("mv a1, %0" : : "r" (time));
    __asm__ volatile ("mv a0, %0" : : "r" (addr));
    __asm__ volatile ("ecall");
    __asm__ volatile ("mv %0, a0" : "=r" (ret));
    return (int)ret;
}

char getc (){
    uint64 ret, addr = 0x41;
    __asm__ volatile ("mv a0, %0" : : "r" (addr));
    __asm__ volatile ("ecall");
    __asm__ volatile ("mv %0, a0" : "=r" (ret));
    return (char)ret;
}
void putc (char c){
    uint64  addr = 0x42;
    __asm__ volatile ("mv a1, %0" : : "r" (c));
    __asm__ volatile ("mv a0, %0" : : "r" (addr));
    __asm__ volatile ("ecall");
}

void scheduler_put (thread_t myHandler){
    uint64  addr = 0x51;
    __asm__ volatile ("mv a1, %0" : : "r" (myHandler));
    __asm__ volatile ("mv a0, %0" : : "r" (addr));
    __asm__ volatile ("ecall");
}

