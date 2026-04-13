#ifndef _PRINTING_HPP_
#define _PRINTING_HPP_

#include "../lib/console.h"
#include "../lib/hw.h"

typedef unsigned long uint64;

extern "C" uint64 copy_and_swap(uint64 &lock, uint64 expected, uint64 desired);

void extern printString(char const *string);

char* getString(char *buf, int max);

int stringToInt(const char *s);

void printInt(int xx, int base=10, int sgn=0);

#endif // _PRINTING_HPP_

