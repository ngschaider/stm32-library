#include "fpu.h"

FPU::FPU() {
	this->data = (FPU_Data*) (0xE000EF30);
}

void FPU::allowFullAccess() {
	this->data->CPACR |= 0b11110000;
}
