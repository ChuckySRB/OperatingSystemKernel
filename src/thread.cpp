//
// Created by os on 9/13/22.
//

//#include "../h/syscall_c.h"
#include "../h/syscall_cpp.hpp"



Thread::Thread(void (*body)(void*), void* arg){
    thread_create(&myHandle, body, arg );
    //throw EXCEPTION;
}

void Thread::run_caller(void*arg){
    Thread* t = (Thread*) arg;
    t->run();
}

void Thread::dispatch(){

    thread_dispatch();
}

void Thread::start(){
    scheduler_put(myHandle);
}

void Thread::sleep (time_t){
}

Thread::Thread(){
    thread_create(&myHandle, &Thread::run_caller, this);
}


Thread::~Thread()

noexcept {}