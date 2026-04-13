//
// Created by os on 8/19/22.
//

#include "../lib/hw.h"


#ifndef mem_allocate
#define mem_allocate




class MemoryAllocator{
private:
    static MemoryAllocator* allocator;
public:
    static MemoryAllocator*  getAllocator();
    static void* memory_alloc (size_t);
    static int memory_free (void*);

protected:
    MemoryAllocator() ;
    ~MemoryAllocator(){ memory_free(allocator);}
};


#endif
