#include <cstdint>
#include <string.h>
#include "terminal.h"
#include "gdt.h"
#include "interrupts.h"
#include "allocator.h"
#include "vfs.h"

extern "C" void kernel_main(void) 
{
	/* Initialize systems */
	init_allocator();
	init_gdt();
	init_interupts();
	init_terminal();
	init_vfs();
	
	printk("Hello, kernel World! %d \n", 1024);
}