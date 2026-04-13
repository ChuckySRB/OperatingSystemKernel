//
// Created by caki on 14.9.22..
//

#ifndef kernel_thread
#define kernel_thread

#include "../lib/hw.h"
#include "kernel_scheduler.hpp"
#include "kernel_c.h"

// Thread Control Block
class TCB
{
public:
    ~TCB() { _mem_free(stack); }

    bool isFinished() const { return finished; }

    void setFinished(bool value) { finished = value; }

    using Body = void (*)(void*);

    static TCB *createThread(Body body, void* arg, uint64* stack);

    static void yield();

    static int thread_exit();

    static TCB *running;

    static void *operator new(size_t n);
    static void *operator new[](size_t n);
    static void operator delete(void *p);
    static void operator delete[](void *p);


private:
    explicit TCB(Body body, void* arg, uint64* stack) :
            body(body), arg(arg),
            stack(stack),
            context({(uint64)&threadWrapper,
                     stack != 0 ? (uint64) &stack[STACK_SIZE-1] : 0
                    }),
            finished(false)
    {
        //if (body != nullptr) { Scheduler::put(this); }
    }

    struct Context
    {
        uint64 ra;
        uint64 sp;
    };

    Body body;
    void* arg;
    uint64 *stack;
    Context context;
    bool finished;

    static void contextSwitch(Context *oldContext, Context *runningContext);
    static void threadWrapper();
    friend class Riscv;
    friend class Sem;
    static void dispatch();
    static void sem_dispatch();
    static uint64 constexpr STACK_SIZE = DEFAULT_STACK_SIZE;
};

#endif
