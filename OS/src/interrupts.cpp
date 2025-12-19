#include "interrupts.h"

void exception_handler_body(int vec)
{
	panic("Exception %d occured\n", vec);
}

void interupt_handler_body(int vec)
{
	panic("Interupt %d occured\n", vec);
}

template <int I>
[[gnu::naked]]
void interupt_handler()
{
	__asm(R"(
		pushl %0
		call %P1
		addl $4, %%esp
		iret
	)" :: "i"(I), "i"(I >= 32 ? interupt_handler_body : exception_handler_body));
}

uint64_t create_descriptor(uint32_t offset, uint16_t selector, uint8_t dpl, gate_type gt)
{
	uint64_t descriptor;
	
	descriptor = static_cast<uint16_t>(offset);
	descriptor |= static_cast<uint64_t>(selector) << 16;
	descriptor |= static_cast<uint64_t>(gt) << 40;
	descriptor |= static_cast<uint64_t>(dpl) << 45;
	descriptor |= static_cast<uint64_t>(1) << 47;
	descriptor |= static_cast<uint64_t>(offset >> 16) << 48;
	
    return descriptor;
}

uint64_t idt_table[256];

template <int ... I>
void init_interupts_body(std::integer_sequence<int, I...> const &)
{
	((idt_table[I] = create_descriptor(
		reinterpret_cast<uint32_t>(interupt_handler<I>),
		kernel_cs,
		0,
		gate_int32
	)), ...);
}


void init_interupts()
{
	init_interupts_body(std::make_integer_sequence<int, 256>{});
	
	struct [[gnu::packed]] {
		uint16_t size;
		uint32_t offset;
	} idtr {
		sizeof(idt_table) - 1,
		reinterpret_cast<uint32_t>(&idt_table)
	};
	
	__asm volatile("lidt %0" :: "m"(idtr));
}