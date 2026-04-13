#include "../h/kernel_c.h"


typedef struct FreeMem {
    struct FreeMem * next;
    struct FreeMem* prev;
    size_t size;
}FreeMem;

FreeMem* fmem_head = 0;


void* _mem_alloc (size_t size_s) {
    size_t size = size_s + 1;
    if (fmem_head == 0){
        fmem_head = (FreeMem*)(HEAP_START_ADDR);
        fmem_head->next = 0;
        fmem_head->prev = 0;
        fmem_head->size = (size_t)(((char*)HEAP_END_ADDR - (char*)HEAP_START_ADDR -1 + MEM_BLOCK_SIZE - 1)/MEM_BLOCK_SIZE);
    }
    for (FreeMem* cur = fmem_head; cur!=0; cur = cur->next){
        if (cur->size < size) continue;
        if (cur->size - size < 2){
            if (cur->prev) cur->prev->next = cur->next;
            else fmem_head = cur->next;
            if (cur->next) cur->next->prev = cur->prev;
            size_t* size_of = (size_t*) cur;
            *size_of = size;
            return (void*)((char*)cur + MEM_BLOCK_SIZE);
        }
        else{
            FreeMem* newfrgm = (FreeMem*)((char*)cur+size*MEM_BLOCK_SIZE);
            if(cur->prev) cur->prev->next = newfrgm;
            else fmem_head = newfrgm;
            if (cur->next) cur->next->prev = newfrgm;
            newfrgm->prev = cur->prev;
            newfrgm->next = cur->next;
            newfrgm->size = cur->size-size;
            size_t* size_of = (size_t*) cur;
            *size_of = size;
            return (void*)((char*)cur + MEM_BLOCK_SIZE);
        }

    }
    return 0;
}

int _mem_free (void* addr_a){
    void * addr = (void*)((char*)addr_a - MEM_BLOCK_SIZE);
    size_t size = *((size_t*)addr);
    if (addr < HEAP_START_ADDR || addr >= HEAP_END_ADDR)
        return -1;
    FreeMem* cur = 0;
    if (!fmem_head || addr<(void*)fmem_head)
        cur = 0;
    else
        for (cur = fmem_head; cur->next != 0 && addr > (void*)(cur->next); cur = cur->next);

    if (cur && (char*)cur+cur->size*MEM_BLOCK_SIZE==addr) {
        cur->size+=size;
        // Try to join cur with the next free segment:
        if (cur->next && (char*)cur+cur->size*MEM_BLOCK_SIZE == (void*)(cur->next)) {
            // Remove the cur->next segment:
            cur->size += cur->next->size;
            cur->next = cur->next->next;
            if (cur->next) cur->next->prev = cur;
        }
        return 0;
    }
    else {
        // Try to append it to the next free segment:
        FreeMem *nxtSeg = cur ? cur->next : fmem_head;
        if (nxtSeg && (void*)((char*)addr + size*MEM_BLOCK_SIZE) == (void *) nxtSeg) {
            FreeMem *newSeg = (FreeMem *) addr;
            newSeg->size = nxtSeg->size + size;
            newSeg->prev = nxtSeg->prev;
            newSeg->next = nxtSeg->next;
            if (nxtSeg->next) nxtSeg->next->prev = newSeg;
            if (nxtSeg->prev) nxtSeg->prev->next = newSeg;
            else fmem_head = newSeg;
            return 0;
        } else
            // No need to join; insert the new segment after cur:
        {
            FreeMem *newSeg = (FreeMem *) addr;
            newSeg->size = size;
            newSeg->prev = cur;
            if (cur) newSeg->next = cur->next;
            else newSeg->next = fmem_head;
            if (newSeg->next) newSeg->next->prev = newSeg;
            if (cur) cur->next = newSeg;
            else fmem_head = newSeg;
            return 0;
        }
    }
}


int _thread_create (thread_t* handle, void(*start_routine)(void*), void* arg){
    return 0;
}
int _thread_exit (){
    return 0;
}
void _thread_dispatch(){

}


int _sem_open (sem_t* handle, unsigned init){
    return 0;
}
int _sem_close (sem_t handle){
    return 0;
}
int _sem_wait (sem_t id){
    return 0;
}
int _sem_signal (sem_t id){
    return 0;
}


int _time_sleep (time_t time){

    return 0;
}

char _getc (){

    return 'c';
}
void _putc (char c){

}