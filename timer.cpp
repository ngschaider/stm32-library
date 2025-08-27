#include "timer.h"
#include <stdint.h>
#include <exception>
#include "utils.h"

Timer::Timer(int num) {
	this->num = num;
	if(num == 1) {
		this->data = (Timer_Data*) 0x40010000;
	} else if(num >= 2 && num <= 7) {
		int index = num - 2;
		this->data = (Timer_Data*) (0x40000000 + 0x0400 * index);
	} else if(num == 8) {
		this->data = (Timer_Data*) (0x40010400);
	} else if(num >= 9 && num <= 11) {
		int index = num - 9;
		this->data = (Timer_Data*) (0x40014000 + 0x0400 * index);
	} else if(num >= 12 && num <= 14) {
		int index = num - 12;
		this->data = (Timer_Data*) (0x40001800 + 0x0400 * index);
	} else {
		throw new std::exception();
	}
}

// CR1
void Timer::setFilterDivision(TimerFilterDivision division) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	uint8_t value = static_cast<uint8_t>(division);
	WRITE_BIT(&this->data->CR1, 8, READ_BIT(value, 0));
	WRITE_BIT(&this->data->CR1, 9, READ_BIT(value, 1));
}
void Timer::setAutoReloadPreload(bool value) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	WRITE_BIT(&this->data->CR1, 7, value);
}

void Timer::setAlignment(TimerAlignment alignment) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(this->getAlignment() == TimerAlignment::EDGE && alignment != TimerAlignment::EDGE) {
		// we want to switch from edge to center
		if(this->getEnabled()) throw new std::exception();
	}

	uint8_t value = static_cast<uint8_t>(alignment);
	WRITE_BIT(&this->data->CR1, 5, READ_BIT(value, 0));
	WRITE_BIT(&this->data->CR1, 6, READ_BIT(value, 1));
}
TimerAlignment Timer::getAlignment() {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	uint8_t value = READ_BIT(this->data->CR1, 6) << 1 | READ_BIT(this->data->CR1, 5);
	return static_cast<TimerAlignment>(value);
}
void Timer::setDirection(TimerDirection direction) {
	// FIXME: This cannot be set when in "Encoder mode" (manual p. 630)
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	TimerAlignment a = this->getAlignment();
	if(a == TimerAlignment::CENTER_IFUP
			|| a == TimerAlignment::CENTER_IFDOWN
			|| a == TimerAlignment::CENTER_IFUPDOWN) {
		throw new std::exception();
	}

	uint8_t value = static_cast<uint8_t>(direction);
	WRITE_BIT(&this->data->CR1, 4, value);
}

void Timer::setOnePulseMode(bool value) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	WRITE_BIT(&this->data->CR1, 3, value);
}
void Timer::setEnabled(bool value) {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	WRITE_BIT(&this->data->CR1, 0, value);
}
bool Timer::getEnabled() {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	return READ_BIT(this->data->CR1, 0);
}

// CR2
// TODO: Add CR2 methods

// SMCR
// TODO: Add SMCR methods

// DIER
// TODO: Add DIER methods

// SR
// TODO: Add SR methods

// EGR
// TODO: Add missing EGR methods

void Timer::reset() {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	SET_BIT(&this->data->EGR, 0);
}


// CCMR1

	// Channel 2
void Timer::setCaptureCompare2Direction(CaptureCompare12Direction direction) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(this->isCaptureCompare2Enabled()) throw new std::exception();

	uint8_t value = static_cast<uint8_t>(direction);
	WRITE_BIT(&this->data->CCMR1, 8, READ_BIT(value, 0));
	WRITE_BIT(&this->data->CCMR1, 9, READ_BIT(value, 1));
}
CaptureCompare12Direction Timer::getCaptureCompare2Direction() {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	uint8_t value = READ_BIT(this->data->CCMR1, 9) << 1 | READ_BIT(this->data->CCMR1, 8);
	return static_cast<CaptureCompare12Direction>(value);
}

		// Output Compare 2
void Timer::setOutputCompare2Mode(OutputCompareMode mode) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(!this->isOutputCompare2Enabled()) throw new std::exception();

	uint8_t value = static_cast<uint8_t>(mode);
	WRITE_BIT(&this->data->CCMR1, 12, READ_BIT(value, 0));
	WRITE_BIT(&this->data->CCMR1, 13, READ_BIT(value, 1));
	WRITE_BIT(&this->data->CCMR1, 14, READ_BIT(value, 2));
}
void Timer::enableOutputCompare2Preload(bool value) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(!this->isOutputCompare2Enabled()) throw new std::exception();

	SET_BIT(&this->data->CCMR1, 11);
}
void Timer::disableOutputCompare2Preload(bool value) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(!this->isOutputCompare2Enabled()) throw new std::exception();

	CLEAR_BIT(&this->data->CCMR1, 11);
}
bool Timer::isOutputCompare2Enabled() {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	return this->getCaptureCompare2Direction() == CaptureCompare12Direction::OUTPUT;
}

		// Input Capture 2
void Timer::setInputCapture2Filter(InputCaptureFilter filter) {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(!this->isInputCapture2Enabled()) throw new std::exception();

	uint8_t value = static_cast<uint8_t>(filter);
	for(int i = 0; i < 4; i++) {
		WRITE_BIT(&this->data->CCMR1, 12+i, READ_BIT(value, i));
	}
}
void Timer::setInputCapture2Prescaler(InputCapturePrescaler filter) {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(!this->isInputCapture2Enabled()) throw new std::exception();

	uint8_t value = static_cast<uint8_t>(filter);
	WRITE_BIT(&this->data->CCMR1, 10, READ_BIT(value, 0));
	WRITE_BIT(&this->data->CCMR1, 11, READ_BIT(value, 1));
}
bool Timer::isInputCapture2Enabled() {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	return this->getCaptureCompare2Direction() != CaptureCompare12Direction::OUTPUT;
}

	// Channel 1
void Timer::setCaptureCompare1Direction(CaptureCompare12Direction direction) {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(this->isCaptureCompare1Enabled()) throw new std::exception();

	// FIXME: Check this!
	if(this->num == 10 || this->num == 11 || this->num == 13 || this->num == 14) {
		if(direction == CaptureCompare12Direction::INPUT_TI2
			|| direction == CaptureCompare12Direction::INPUT_TRC) {
			throw new std::exception();
		}
	}

	uint8_t value = static_cast<uint8_t>(direction);
	WRITE_BIT(&this->data->CCMR1, 0, READ_BIT(value, 0));
	WRITE_BIT(&this->data->CCMR1, 1, READ_BIT(value, 1));
}
CaptureCompare12Direction Timer::getCaptureCompare1Direction() {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	uint8_t value = READ_BIT(this->data->CCMR1, 1) << 1 | READ_BIT(this->data->CCMR1, 0);
	return static_cast<CaptureCompare12Direction>(value);
}

		// Output Compare 1
void Timer::setOutputCompare1Mode(OutputCompareMode mode) {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(!this->isOutputCompare1Enabled()) throw new std::exception();

	uint8_t value = static_cast<uint8_t>(mode);
	WRITE_BIT(&this->data->CCMR1, 4, READ_BIT(value, 0));
	WRITE_BIT(&this->data->CCMR1, 5, READ_BIT(value, 1));
	WRITE_BIT(&this->data->CCMR1, 6, READ_BIT(value, 2));
}
void Timer::enableOutputCompare1Preload(bool value) {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(!this->isOutputCompare1Enabled()) throw new std::exception();
	SET_BIT(&this->data->CCMR1, 3);
}
void Timer::disableOutputCompare1Preload(bool value) {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(!this->isOutputCompare1Enabled()) throw new std::exception();
	CLEAR_BIT(&this->data->CCMR1, 3);
}
bool Timer::isOutputCompare1Enabled() {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	return this->getCaptureCompare1Direction() == CaptureCompare12Direction::OUTPUT;
}

		// Input Capture 1
void Timer::setInputCapture1Filter(InputCaptureFilter filter) {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(!this->isInputCapture1Enabled()) throw new std::exception();

	uint8_t value = static_cast<uint8_t>(filter);
	for(int i = 0; i < 4; i++) {
		WRITE_BIT(&this->data->CCMR1, 4+i, READ_BIT(value, i));
	}
}
void Timer::setInputCapture1Prescaler(InputCapturePrescaler filter) {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(!this->isInputCapture1Enabled()) throw new std::exception();
	uint8_t value = static_cast<uint8_t>(filter);
	WRITE_BIT(&this->data->CCMR1, 2, READ_BIT(value, 0));
	WRITE_BIT(&this->data->CCMR1, 3, READ_BIT(value, 1));
}
bool Timer::isInputCapture1Enabled() {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	return this->getCaptureCompare1Direction() != CaptureCompare12Direction::OUTPUT;
}

// CCMR2

	// Channel 4
void Timer::setCaptureCompare4Direction(CaptureCompare34Direction direction) {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(this->isCaptureCompare4Enabled()) throw new std::exception();
	uint8_t value = static_cast<uint8_t>(direction);
	WRITE_BIT(&this->data->CCMR2, 8, READ_BIT(value, 0));
	WRITE_BIT(&this->data->CCMR2, 9, READ_BIT(value, 1));
}
CaptureCompare34Direction Timer::getCaptureCompare4Direction() {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	uint8_t value = READ_BIT(this->data->CCMR2, 9) << 1 | READ_BIT(this->data->CCMR2, 8);
	return static_cast<CaptureCompare34Direction>(value);
}

		// Output Compare 4
void Timer::setOutputCompare4Mode(OutputCompareMode mode) {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(!this->isOutputCompare4Enabled()) throw new std::exception();

	uint8_t value = static_cast<uint8_t>(mode);
	WRITE_BIT(&this->data->CCMR2, 12, READ_BIT(value, 0));
	WRITE_BIT(&this->data->CCMR2, 13, READ_BIT(value, 1));
	WRITE_BIT(&this->data->CCMR2, 14, READ_BIT(value, 2));
}
void Timer::enableOutputCompare4Preload(bool value) {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(!this->isOutputCompare4Enabled()) throw new std::exception();

	SET_BIT(&this->data->CCMR2, 11);
}
void Timer::disableOutputCompare4Preload(bool value) {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(!this->isOutputCompare4Enabled()) throw new std::exception();

	CLEAR_BIT(&this->data->CCMR2, 11);
}
bool Timer::isOutputCompare4Enabled() {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	return this->getCaptureCompare4Direction() == CaptureCompare34Direction::OUTPUT;
}

		// Input Capture 4
void Timer::setInputCapture4Filter(InputCaptureFilter filter) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(!this->isInputCapture4Enabled()) throw new std::exception();

	uint8_t value = static_cast<uint8_t>(filter);
	for(int i = 0; i < 4; i++) {
		WRITE_BIT(&this->data->CCMR2, 12+i, READ_BIT(value, i));
	}
}
void Timer::setInputCapture4Prescaler(InputCapturePrescaler filter) {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(!this->isInputCapture4Enabled()) throw new std::exception();

	uint8_t value = static_cast<uint8_t>(filter);
	WRITE_BIT(&this->data->CCMR2, 10, READ_BIT(value, 0));
	WRITE_BIT(&this->data->CCMR2, 11, READ_BIT(value, 1));
}
bool Timer::isInputCapture4Enabled() {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	return this->getCaptureCompare2Direction() != CaptureCompare12Direction::OUTPUT;
}

	// Channel 3
void Timer::setCaptureCompare3Direction(CaptureCompare34Direction direction) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(this->isCaptureCompare3Enabled()) throw new std::exception();

	uint8_t value = static_cast<uint8_t>(direction);
	WRITE_BIT(&this->data->CCMR2, 0, READ_BIT(value, 0));
	WRITE_BIT(&this->data->CCMR2, 1, READ_BIT(value, 1));
}
CaptureCompare34Direction Timer::getCaptureCompare3Direction() {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	uint8_t value = READ_BIT(this->data->CCMR2, 1) << 1 | READ_BIT(this->data->CCMR2, 0);
	return static_cast<CaptureCompare34Direction>(value);
}

		// Output Compare 3
void Timer::setOutputCompare3Mode(OutputCompareMode mode) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(!this->isOutputCompare3Enabled()) throw new std::exception();

	uint8_t value = static_cast<uint8_t>(mode);
	WRITE_BIT(&this->data->CCMR2, 4, READ_BIT(value, 0));
	WRITE_BIT(&this->data->CCMR2, 5, READ_BIT(value, 1));
	WRITE_BIT(&this->data->CCMR2, 6, READ_BIT(value, 2));
}
void Timer::enableOutputCompare3Preload(bool value) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(!this->isOutputCompare3Enabled()) throw new std::exception();

	SET_BIT(&this->data->CCMR2, 3);
}
void Timer::disableOutputCompare3Preload(bool value) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(!this->isOutputCompare3Enabled()) throw new std::exception();

	CLEAR_BIT(&this->data->CCMR2, 3);
}
bool Timer::isOutputCompare3Enabled() {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	return this->getCaptureCompare1Direction() == CaptureCompare12Direction::OUTPUT;
}

		// Input Capture 3
void Timer::setInputCapture3Filter(InputCaptureFilter filter) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(!this->isInputCapture3Enabled()) throw new std::exception();

	uint8_t value = static_cast<uint8_t>(filter);
	for(int i = 0; i < 4; i++) {
		WRITE_BIT(&this->data->CCMR2, 4+i, READ_BIT(value, i));
	}
}
void Timer::setInputCapture3Prescaler(InputCapturePrescaler filter) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(!this->isInputCapture3Enabled()) throw new std::exception();

	uint8_t value = static_cast<uint8_t>(filter);
	WRITE_BIT(&this->data->CCMR2, 2, READ_BIT(value, 0));
	WRITE_BIT(&this->data->CCMR2, 3, READ_BIT(value, 1));
}
bool Timer::isInputCapture3Enabled() {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	return this->getCaptureCompare2Direction() != CaptureCompare12Direction::OUTPUT;
}

// CCER

void Timer::setCaptureCompare4Polarity(CaptureComparePolarity polarity) {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(polarity == CaptureComparePolarity::RESERVED) throw new std::exception();

	if(this->getLock() >= 2) throw new std::exception();

	uint8_t value = static_cast<uint8_t>(polarity);
	if(this->isOutputCompare4Enabled()) {
		if(polarity != CaptureComparePolarity::ACTIVE_HIGH
				&& polarity != CaptureComparePolarity::ACTIVE_LOW) {
			throw new std::exception();
		}
		WRITE_BIT(&this->data->CCER, 9, READ_BIT(value, 0));
	} else if(this->isInputCapture4Enabled()) {
		if(polarity != CaptureComparePolarity::NONINVERTED_RISING
				&& polarity != CaptureComparePolarity::INVERTED_FALLING
				&& polarity != CaptureComparePolarity::NONINVERTED_BOTH) {
			throw new std::exception();
		}
		WRITE_BIT(&this->data->CCER, 13, READ_BIT(value, 0));
		WRITE_BIT(&this->data->CCER, 15, READ_BIT(value, 1));
	}
}
void Timer::setCaptureCompare4Enabled(bool value) {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	WRITE_BIT(&this->data->CCER, 12, value);
}
bool Timer::isCaptureCompare4Enabled() {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	return READ_BIT(this->data->CCER, 12);
}
void Timer::setCaptureCompare3Polarity(CaptureComparePolarity polarity) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(polarity == CaptureComparePolarity::RESERVED) throw new std::exception();

	if(this->getLock() >= 2) throw new std::exception();

	uint8_t value = static_cast<uint8_t>(polarity);
	if(this->isOutputCompare3Enabled()) {
		if(polarity != CaptureComparePolarity::ACTIVE_HIGH
				&& polarity != CaptureComparePolarity::ACTIVE_LOW) {
			throw new std::exception();
		}

		WRITE_BIT(&this->data->CCER, 9, READ_BIT(value, 0));
	} else if(this->isInputCapture3Enabled()) {
		if(polarity != CaptureComparePolarity::NONINVERTED_RISING
				&& polarity != CaptureComparePolarity::INVERTED_FALLING
				&& polarity != CaptureComparePolarity::NONINVERTED_BOTH) {
			throw new std::exception();
		}

		WRITE_BIT(&this->data->CCER, 9, READ_BIT(value, 0));
		WRITE_BIT(&this->data->CCER, 11, READ_BIT(value, 1));
	}
}
void Timer::setCaptureCompare3Enabled(bool value) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	WRITE_BIT(&this->data->CCER, 8, value);
}
bool Timer::isCaptureCompare3Enabled() {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	return READ_BIT(this->data->CCER, 8);
}
void Timer::setCaptureCompare2Polarity(CaptureComparePolarity polarity) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(polarity == CaptureComparePolarity::RESERVED) throw new std::exception();

	if(this->getLock() >= 2) throw new std::exception();

	uint8_t value = static_cast<uint8_t>(polarity);

	if(this->isOutputCompare2Enabled()) {
		if(polarity != CaptureComparePolarity::ACTIVE_HIGH
				&& polarity != CaptureComparePolarity::ACTIVE_LOW) {
			throw new std::exception();
		}
		WRITE_BIT(&this->data->CCER, 5, READ_BIT(value, 0));
	} else if(this->isInputCapture2Enabled()) {
		if(polarity != CaptureComparePolarity::NONINVERTED_RISING
				&& polarity != CaptureComparePolarity::INVERTED_FALLING
				&& polarity != CaptureComparePolarity::NONINVERTED_BOTH) {
			throw new std::exception();
		}

		WRITE_BIT(&this->data->CCER, 5, READ_BIT(value, 0));
		WRITE_BIT(&this->data->CCER, 7, READ_BIT(value, 1));
	}
}
void Timer::setCaptureCompare2Enabled(bool value) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	WRITE_BIT(&this->data->CCER, 4, value);
}
bool Timer::isCaptureCompare2Enabled() {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	return READ_BIT(this->data->CCER, 4);
}
void Timer::setCaptureCompare1Polarity(CaptureComparePolarity polarity) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(polarity == CaptureComparePolarity::RESERVED) throw new std::exception();

	if(this->num == 1 || this->num == 8) {
		if(this->getLock() >= 2) throw new std::exception();
	}

	uint8_t value = static_cast<uint8_t>(polarity);
	if(this->isOutputCompare1Enabled()) {
		if(polarity != CaptureComparePolarity::ACTIVE_HIGH
				&& polarity != CaptureComparePolarity::ACTIVE_LOW) {
			throw new std::exception();
		}
		WRITE_BIT(&this->data->CCER, 1, READ_BIT(value, 0));
	} else if(this->isInputCapture1Enabled()) {
		if(polarity != CaptureComparePolarity::NONINVERTED_RISING
				&& polarity != CaptureComparePolarity::INVERTED_FALLING
				&& polarity != CaptureComparePolarity::NONINVERTED_BOTH) {
			throw new std::exception();
		}

		WRITE_BIT(&this->data->CCER, 1, READ_BIT(value, 0));
		WRITE_BIT(&this->data->CCER, 3, READ_BIT(value, 1));
	}
}
void Timer::setCaptureCompare1Enabled(bool value) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	WRITE_BIT(&this->data->CCER, 0, value);
}
bool Timer::isCaptureCompare1Enabled() {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	return READ_BIT(this->data->CCER, 0);
}


// CNT
void Timer::setCounterValue(uint16_t value) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	this->data->CNT = value;
}
uint16_t Timer::getCounterValue(uint16_t value) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	return this->data->CNT;
}

// PSC
void Timer::setPrescaler(uint16_t prescaler) {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	this->data->PSC = prescaler;
}

// ARR
void Timer::setAutoReloadValue(uint16_t value) {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	this->data->ARR = value;
}
uint16_t Timer::getAutoReloadValue() {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	return this->data->ARR;
}

// RCR
void Timer::setRepetitionCounterValue(uint8_t value) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	this->data->RCR &= 0xFF00; // clear the lower byte
	this->data->RCR |= value; // apply the value
}
uint8_t Timer::getRepetitionCounterValue() {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	return this->data->RCR;
}

// CCR1
void Timer::setCaptureCompare1Value(uint16_t value) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(this->isInputCapture1Enabled()) {
		throw new std::exception();
	} else if(this->isOutputCompare1Enabled()) {
		this->data->CCR1 = value;
	}
}
uint16_t Timer::getCaptureCompare1Value() {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	return this->data->CCR1;
}

// CCR2
void Timer::setCaptureCompare2Value(uint16_t value) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(this->isInputCapture2Enabled()) {
		throw new std::exception();
	} else if(this->isOutputCompare2Enabled()) {
		this->data->CCR2 = value;
	}
}
uint16_t Timer::getCaptureCompare2Value() {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	return this->data->CCR2;
}

// CCR3
void Timer::setCaptureCompare3Value(uint16_t value) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(this->isInputCapture3Enabled()) {
		throw new std::exception();
	} else if(this->isOutputCompare3Enabled()) {
		this->data->CCR2 = value;
	}
}
uint16_t Timer::getCaptureCompare3Value() {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	return this->data->CCR3;
}

// CCR4
void Timer::setCaptureCompare4Value(uint16_t value) {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(this->isInputCapture4Enabled()) {
		throw new std::exception();
	} else if(this->isOutputCompare4Enabled()) {
		this->data->CCR4 = value;
	}
}
uint16_t Timer::getCaptureCompare4Value() {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	return this->data->CCR4;
}

// BDTR
void Timer::setMainOutputEnabled(bool value) {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	WRITE_BIT(&this->data->BDTR, 15, value);
}
bool Timer::getMainOutputEnabled() {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	return READ_BIT(this->data->BDTR, 15);
}

void Timer::setAutomaticOutputEnable(bool value) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(this->getLock() >= 1) throw new std::exception();
	WRITE_BIT(&this->data->BDTR, 14, value);
}
bool Timer::getAutomaticOutputEnable() {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	return READ_BIT(this->data->BDTR, 14);
}
void Timer::setBreakPolarity(BreakPolarity polarity) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(this->getLock() >= 1) throw new std::exception();

	bool value = static_cast<bool>(polarity);
	WRITE_BIT(&this->data->BDTR, 13, value);
}
BreakPolarity Timer::getBreakPolarity() {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	return (BreakPolarity) READ_BIT(this->data->BDTR, 13);
}
void Timer::setBreakEnabled(bool value) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(this->getLock() >= 1) throw new std::exception();
	WRITE_BIT(&this->data->BDTR, 12, value);
}
bool Timer::getBreakEnabled() {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	return READ_BIT(this->data->BDTR, 12);
}
void Timer::setLock(int level) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	if(this->getLock() != 0) throw new std::exception();
	if(level < 0 || level > 3) throw new std::exception();
	WRITE_BIT(&this->data->BDTR, 8, READ_BIT(level, 0));
	WRITE_BIT(&this->data->BDTR, 9, READ_BIT(level, 1));
}
int Timer::getLock() {
	if(this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		// Timer does not have a locking feature.
		// Return "Nothing locked"...
		return 0;
	}

	return READ_BIT(this->data->BDTR, 9) << 1 | READ_BIT(this->data->BDTR, 8);
}

void Timer::setDeadtime(uint8_t setupValue) {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	// TODO: Change this so the function accepts a time and calculates the needed register value itself
	this->data->BDTR &= 0xFF00; // clear lower byte
	this->data->BDTR |= setupValue; // apply setupValue
}


// OR
void Timer::enableRemappingHSERTC() {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	SET_BIT(&this->data->OR, 1);
	CLEAR_BIT(&this->data->OR, 0);
}
void Timer::disableRemappingHSERTC() {
	if(this->num == 1 || this->num == 2 || this->num == 3 || this->num == 4
			|| this->num == 5 || this->num == 6 || this->num == 7 || this->num == 8
			|| this->num == 9 || this->num == 10 || this->num == 11 || this->num == 12
			|| this->num == 13 || this->num == 14) {
		throw new std::exception();
	}

	CLEAR_BIT(&this->data->OR, 1);
	CLEAR_BIT(&this->data->OR, 0);
}
