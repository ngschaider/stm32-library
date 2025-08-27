#pragma once

#include <stdint.h>

static inline void CLEAR_BIT(volatile uint32_t* reg, int bitpos) {
	*reg &= ~(1 << bitpos);
}

static inline void SET_BIT(volatile uint32_t* reg, int bitpos) {
	*reg |= (1 << bitpos);
}

static inline void TOGGLE_BIT(volatile uint32_t* reg, int bitpos) {
	*reg ^= (1 << bitpos);
}

static inline void WRITE_BIT(volatile uint32_t* reg, int bitpos, bool value) {
	if(value) {
		SET_BIT(reg, bitpos);
	} else {
		CLEAR_BIT(reg, bitpos);
	}
}

static inline bool READ_BIT(volatile uint32_t reg, int bitpos) {
	return (reg & (1 << bitpos)) >> bitpos;
}

static inline void delay_cycles(volatile uint64_t count) {
  while (count--) (void) 0;
}
