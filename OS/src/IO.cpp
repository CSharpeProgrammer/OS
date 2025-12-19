#include "IO.h"

void outb (uint16_t port, uint8_t data)
{
	__asm volatile("outb %0, %1" :: "a"(data), "Nd"(port));
}

uint8_t inb (uint16_t port)
{
	uint8_t data;
	__asm volatile("inb %1, %0" : "=a"(data) : "Nd"(port));
	return data;
}