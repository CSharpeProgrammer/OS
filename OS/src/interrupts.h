#pragma once
#include <cstdint>
#include <utility>
#include "terminal.h"
#include "gdt.h"

enum gate_type {
	gate_int32 = 0xE
};

void init_interupts();