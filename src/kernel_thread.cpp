//
// Created by caki on 14.9.22..
//

#include "../h/kernel_thread.hpp"
#include "../h/riscv.hpp"

TCB *TCB::running = nullptr;

TCB *TCB::createThread(Body body, void* arg, uint64* stack)
{
    TCB* tcb = new TCB(body, arg, stack);
    //if (running == nullptr) running = tcb;
   // if (body != nullptr) { Scheduler::put(tcb); }
    return tcb;
}

int TCB::thread_exit(){
    if (running){
        running->setFinished(true);
        yield();
        return 0;
    }
    return -1;
}

void TCB::yield()
{
    uint64 addr = 0x13;
    __asm__ volatile("mv a0, %0" : : "r" (addr));
    __asm__ volatile("ecall");
}

void TCB::dispatch()
{
        TCB *old = running;
        if (old && !old->isFinished()) { Scheduler::put(old); }
        running = Scheduler::get();
        if (running)
            TCB::contextSwitch(&old->context, &running->context);
}


void TCB::threadWrapper() {
    Riscv::popSppSpie();
    running->body(running->arg);
    running->setFinished(true);
    TCB::yield();
}



void* TCB::operator new(size_t n){
    return _mem_alloc((n+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);
}

void* TCB::operator new[](size_t n){
    return _mem_alloc((n+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);
}
void TCB::operator delete(void *p){
    _mem_free(p);
}
void TCB::operator delete[](void *p){
    _mem_free(p);
}

void TCB::sem_dispatch() {
    TCB *old = running;
    //if (old && !old->isFinished()) { //Scheduler::put(old); }
    running = Scheduler::get();
    if (running)
        TCB::contextSwitch(&old->context, &running->context);
}

