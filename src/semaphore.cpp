//
// Created by os on 9/15/22.
//


#include "../h/syscall_cpp.hpp"

Semaphore::Semaphore(unsigned int init) {
    sem_open(&myHandle, init);
}

void Semaphore::wait() {
    sem_wait(myHandle);
}
void Semaphore::signal() {
    sem_signal(myHandle);
}

Semaphore::~Semaphore() {
    sem_close(myHandle);
}