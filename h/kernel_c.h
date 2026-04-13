#pragma once

#include "../lib/hw.h"

#ifdef __cplusplus
extern "C" {
#endif



void* _mem_alloc (size_t size);
int _mem_free (void*);

typedef struct _thread _thread;
typedef _thread* thread_t;
int _thread_create (thread_t* handle, void(*start_routine)(void*), void* arg);
int _thread_exit ();
void _thread_dispatch();

typedef struct _sem _sem;
typedef _sem* sem_t;
int _sem_open (sem_t* handle, unsigned init);
int _sem_close (sem_t handle);
int _sem_wait (sem_t id);
int _sem_signal (sem_t id);

typedef unsigned long time_t;
int _time_sleep (time_t);

//const int EOF = -1;
char _getc ();
void _putc (char);

#ifdef __cplusplus
}
#endif
