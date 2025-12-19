#include "allocator.h"

uint8_t* program_break;
uint8_t* program_break_end;

extern "C" void* sbrk(intptr_t increment)
{
	void* result = program_break;

	program_break += increment;

	if (program_break >= program_break_end)
	{
		terminal_writestring("Out of memory\n");

		while (1);
	}
	return result;
}

void init_allocator()
{
	for (size_t i = 0; i < 1024; ++i)
	{
		memory_page_table[i] = (0x400000 + i * 4096) | 0b11;
	}
	boot_page_directory[769] = ((uint32_t)memory_page_table - 0xC0000000) | 0b11;

	program_break = (uint8_t*)0xC0400000;
	program_break_end = (uint8_t*)0xC0800000;
}