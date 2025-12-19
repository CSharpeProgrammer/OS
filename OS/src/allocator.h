#pragma once
#include <stdint.h>
#include <stddef.h>
#include <sys/types.h>
#include <stdlib.h>
#include "terminal.h"

extern uint32_t memory_page_table[1024];
extern uint32_t boot_page_directory[1024];

extern "C" void* sbrk(intptr_t increment);
void init_allocator();