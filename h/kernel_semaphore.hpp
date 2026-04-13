//
// Created by os on 9/15/22.
//

#include "../h/list.hpp"
#include "../h/kernel_thread.hpp"

#ifndef PROJECT_BASE_V1_1_KERNEL_SEMAPHORE_HPP
#define PROJECT_BASE_V1_1_KERNEL_SEMAPHORE_HPP


class Sem{
public:
    Sem (int init):value(init){}
    ~Sem ();
    void wait ();
    void signal ();
    static void close(Sem*);
    friend void signalWait(Sem* s, Sem* w);
    int get_value (){return value;}

    static Sem* createSemaphore(int i = 1);
    static void *operator new(size_t n);
    static void *operator new[](size_t n);
    static void operator delete(void *p);
    static void operator delete[](void *p);
protected:

    void block();
    void deblock();

    int value;

private:

    List<TCB> BlockedThreads;

};


#endif //PROJECT_BASE_V1_1_KERNEL_SEMAPHORE_HPP
