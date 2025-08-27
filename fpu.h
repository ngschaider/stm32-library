#pragma once

#include <stdint.h>

typedef struct {
	volatile uint32_t CPACR;
	volatile uint32_t FPCCR;
	volatile uint32_t FPCAR;
	volatile uint32_t FPSCR;
	volatile uint32_t FPDSCR;
} FPU_Data;

class FPU {
private:
	FPU_Data* data;
public:
	FPU();

	void allowFullAccess();
};
