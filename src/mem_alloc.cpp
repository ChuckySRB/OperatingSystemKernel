//
// Created by os on 8/19/22.
//

#include "../h/mem_alloc.hpp"
#include "../h/syscall_c.h"
#include "../h/syscall_cpp.hpp"

MemoryAllocator *MemoryAllocator::allocator = nullptr;


void* operator new (size_t size)  {
    return mem_alloc(size);
}
void operator delete (void* addr) {
    mem_free(addr);
}
void* operator new[](size_t size)  {
    return mem_alloc(size);
}
void operator delete[](void* addr) noexcept{
    mem_free(addr);
}



void* MemoryAllocator::memory_alloc (size_t size){
    return mem_alloc(size);
}
int MemoryAllocator::memory_free (void* addr){
    return mem_free(addr);
}

MemoryAllocator* MemoryAllocator::getAllocator() {
    if (! allocator)
        allocator = (MemoryAllocator*)mem_alloc(sizeof (MemoryAllocator));
    return allocator;
}
