#include <cstdint>
#include "gdt.h"
 
uint64_t create_descriptor(uint32_t base, uint32_t limit, uint16_t flag)
{
    uint64_t descriptor;
 
    // Create the high 32 bit segment
    descriptor  =  limit       & 0x000F0000;         // set limit bits 19:16
    descriptor |= (flag <<  8) & 0x00F0FF00;         // set type, p, dpl, s, g, d/b, l and avl fields
    descriptor |= (base >> 16) & 0x000000FF;         // set base bits 23:16
    descriptor |=  base        & 0xFF000000;         // set base bits 31:24
 
    // Shift by 32 to allow for low part of segment
    descriptor <<= 32;
 
    // Create the low 32 bit segment
    descriptor |= base  << 16;                       // set base bits 15:0
    descriptor |= limit  & 0x0000FFFF;               // set limit bits 15:0
 
    return descriptor;
}

uint64_t gdt_table[5];

void init_gdt()
{
	gdt_table[sel_null] = create_descriptor(0, 0, 0);
    gdt_table[sel_kernel_code] = create_descriptor(0, 0x000FFFFF, (GDT_CODE_PL0));
    gdt_table[sel_kernel_data] = create_descriptor(0, 0x000FFFFF, (GDT_DATA_PL0));
    gdt_table[sel_user_code] = create_descriptor(0, 0x000FFFFF, (GDT_CODE_PL3));
    gdt_table[sel_user_data] = create_descriptor(0, 0x000FFFFF, (GDT_DATA_PL3));
	
	struct [[gnu::packed]] {
		uint16_t size;
		uint32_t offset;
	} gdtr {
		sizeof(gdt_table) - 1,
		reinterpret_cast<uint32_t>(&gdt_table)
	};
	
	__asm volatile("lgdt %0" :: "m"(gdtr));
	__asm volatile(R"(
		ljmp %0, $reload_cs
	reload_cs:
	)"::"i"(kernel_cs));
	__asm volatile("movl %0, %%ds" :: "r"(kernel_ds));
	__asm volatile("movl %0, %%ss" :: "r"(kernel_ds));
	__asm volatile("movl %0, %%es" :: "r"(kernel_ds));
	__asm volatile("movl %0, %%fs" :: "r"(kernel_ds));
	__asm volatile("movl %0, %%gs" :: "r"(kernel_ds));
}