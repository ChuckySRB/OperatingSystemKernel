//
// Created by os on 8/19/22.
//
#pragma once

#include "../lib/hw.h"

#ifdef __cplusplus
extern "C" {
#endif



void* mem_alloc (size_t size);
int mem_free (void*);

typedef struct _thread _thread;
typedef _thread* thread_t;
int thread_create (thread_t* handle, void(*start_routine)(void*), void* arg);
int thread_exit ();
void thread_dispatch();

void scheduler_put(thread_t);

typedef struct _sem _sem;
typedef _sem* sem_t;
int sem_open (sem_t* handle, unsigned init);
int sem_close (sem_t handle);
int sem_wait (sem_t id);
int sem_signal (sem_t id);

typedef unsigned long time_t;
int time_sleep (time_t);

extern int EOF;
char getc ();
void putc (char);



#ifdef __cplusplus
}
#endif
