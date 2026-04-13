//
// Created by marko on 20.4.22..
//
/*
#include "../h/kernel_c.h"

using size_t = decltype(sizeof(0));

void *operator new(size_t n)
{

    return _mem_alloc((n+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);
}

void *operator new[](size_t n)
{
    return _mem_alloc((n+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);
}

void operator delete(void *p) noexcept
{
    _mem_free(p);
}

void operator delete[](void *p) noexcept
{
    _mem_free(p);
}*/