//
// Created by os on 9/15/22.
//

#include "../h/kernel_semaphore.hpp"



Sem::~Sem() {/*
    for (IteratorCollection* it=blocked->getIterator();
         !it->isDone(); it->next()) {
        Thread* t = (Thread*)it->currentItem();
        Scheduler::Instance()->put(t);
    }
    unlock();
    */
}

void Sem::wait() {
    if (--value<0)
        block();
}

void Sem::signal() {
    if (value++<0)
        deblock();
}

void signalWait(Sem *s, Sem *w) {
    if (s && s->value++<0) s->deblock();
    if (w && --w->value<0) w->block();
}

void Sem::block() {
    TCB* old;
    if ((old = TCB::running)!=0) {
        BlockedThreads.addLast(old);
        TCB::running = Scheduler::get();
        TCB::contextSwitch(&old->context, &TCB::running->context); // context switch
        //TCB::sem_dispatch();
        //TCB::dispatch();
    } else return;
}

void Sem::deblock() {
    TCB* t = BlockedThreads.removeFirst();
    Scheduler::put(t);
}

Sem *Sem::createSemaphore(int i) {
    {return new Sem(i);}
}

void* Sem::operator new(size_t n){
    return _mem_alloc((n+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);
}

void* Sem::operator new[](size_t n){
    return _mem_alloc((n+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);
}
void Sem::operator delete(void *p){
    _mem_free(p);
}
void Sem::operator delete[](void *p){
    _mem_free(p);
}

void Sem::close(Sem *s) {
    delete s;
}
