//
// Created by marko on 20.4.22..
//

#include "../h/riscv.hpp"
#include "../h/kernel_c.h"
#include "../h/kernel_semaphore.hpp"
#include "../h/print.hpp"
#include "../lib/console.h"


void Riscv::popSppSpie()
{
    __asm__ volatile ("csrw sepc, ra");
    __asm__ volatile ("sret");
}

void Riscv::interupt_enable(){
    __asm__ volatile ("csrw stvec, %[vector]" : : [vector] "r" (&SupervisorTrap));
}

void Riscv::handleSupervisorTrap(){
    uint64 scauseVar,sstatus, sepc;
    __asm__ volatile("csrr %[func], scause" : [func] "=r"(scauseVar));
    if (scauseVar == 0x09 || scauseVar == 0x08){
        uint64  functAddr, var1, var2, var3, var4, ret = 0;

        functAddr = r_a0();
        var1 = r_a1();
        var2 = r_a2();
        var3 = r_a3();
        var4 = r_a4();

        sstatus = r_sstatus();
        sepc = r_sepc() +4;

        if (functAddr == 0x01){
            ret = (uint64)_mem_alloc((size_t)var1);
        }
        else if (functAddr == 0x02){
            ret = (uint64)_mem_free((void*)var1);
        }
        else if (functAddr == 0x11){
            TCB* handle = TCB::createThread( (void(*)(void *))var2, (void *)var3, (uint64*)var4);
            TCB** t = (TCB**)var1;
            if (handle == 0) ret = -1;
            (*t) = handle;
        }
        else if (functAddr == 0x12){
            ret = (uint64)TCB::thread_exit();
        }
        else if (functAddr == 0x13){

            TCB::dispatch();

        }else if (functAddr == 0x21){
            Sem* handler = Sem::createSemaphore((int) var2);
            Sem** s = (Sem**)var1;
            if (handler == 0) ret = -1;
            (*s) = handler;
        }else if (functAddr == 0x22){
            Sem* sem = (Sem*)var1;
            if (sem) Sem::close(sem);
            else ret = -1;
        }
        else if (functAddr == 0x23){
            Sem* sem = (Sem*)var1;
            if (sem) sem->wait();
            else ret = -1;
        }
        else if (functAddr == 0x24){
            Sem* sem = (Sem*)var1;
            if (sem) sem->signal();
            else ret = -1;
        }
        else if (functAddr == 0x31){
            ret = (uint64)_time_sleep((time_t)var1);
        }
        else if (functAddr == 0x41){
            ret = (uint64)_getc();
        }else if (functAddr == 0x42){
            _putc((char)var1);
        }
        else if (functAddr == 0x51){
            Scheduler::put((TCB*)var1);
        }
        wr_a0(ret);
        w_sepc(sepc);
        w_sstatus(sstatus);
    }
    else if(scauseVar == 0x05){
        printString("Not allowed reading addres!\n");
        printString("sstatus: ");
        printInt(r_sstatus());
        printString("\nsepc: ");
        printInt(r_sepc());
    }
    else if(scauseVar == 0x07){
        printString("Not allowed wrriting addres!\n");
        printString("sstatus: ");
        printInt(r_sstatus());
        printString("\nsepc: ");
        printInt(r_sepc());

    }
    else if(scauseVar == 0x02){
        printString("Illegal instruction!\n");
        printString("sstatus: ");
        printInt(r_sstatus());
        printString("\nsepc: ");
        printInt(r_sepc());
    }
    else if (scauseVar == 0x8000000000000001UL){
        mc_sip(SIP_SSIE);
    }
    else if (scauseVar == 0x8000000000000009UL){
        console_handler();
    }
    else{
        printString("Unexpected interupt!");
        printString("sstatus: ");
        printInt(r_sstatus());
        printString("\nsepc: ");
        printInt(r_sepc());
    }

}
