//
// Created by os on 9/13/22.
//


#include "../h/riscv.hpp"
#include "../h/kernel_thread.hpp"
#include "../h/print.hpp"

extern void userMain();

void userMainWrapper(void* arg){
    userMain();
}



int main(){
    Riscv::interupt_enable();
    uint64* stack = (uint64*)_mem_alloc((DEFAULT_STACK_SIZE+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);
    TCB* usermain = TCB::createThread(&userMainWrapper, 0, stack);
    TCB* prva = TCB::createThread(0, 0, 0);
    TCB::running = prva;
    Scheduler::put(usermain);
    while(!usermain->isFinished())
        TCB::yield();
    printString("Main Done\n");
    return 0;
}