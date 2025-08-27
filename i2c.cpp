#include "i2c.h"
#include <stdint.h>
#include "utils.h"
#include <exception>

I2C::I2C(int num) {
	this->data = (I2C_Data*) (0x40005400 + num * 0x400);
}

// CR1
void I2C::enableACK() {
	SET_BIT(&this->data->CR1, 10);
}
void I2C::disableACK() {
	CLEAR_BIT(&this->data->CR1, 10);
}
void I2C::start() {
	SET_BIT(&this->data->CR1, 9);
	while(READ_BIT(this->data->CR1, 9)) {
		(void) 0;
	}
}
void I2C::stop() {
	SET_BIT(&this->data->CR1, 8);
	while(READ_BIT(this->data->CR1, 8)) {
		(void) 0;
	}
}
void I2C::setEnabled(bool value) {
	WRITE_BIT(&this->data->CR1, 0, value);
}

// CR2
void I2C::setFrequency(int freqMHz) {
	if(freqMHz < 2 || freqMHz > 50) {
		throw new std::exception();
	}

	for(int i = 0; i < 6; i++) {
		WRITE_BIT(&this->data->CR2, i, READ_BIT(freqMHz, i));
	}
}

void I2C::setAddress(uint8_t address) {
	if(READ_BIT(address, 7)) {
		throw new std::exception();
	}

	for(int i = 0; i < 8; i++) {
		WRITE_BIT(&this->data->CR1, i + 1, READ_BIT(address, i));
	}
}

// OAR1

// OAR2

// DR
void I2C::write(uint8_t value) {
	this->data->DR = (this->data->DR & 0xFF00) | value;
}
uint8_t I2C::read() {
	return this->data->DR;
}

// SR1
bool I2C::isTransmitBufferEmpty() {
	return READ_BIT(this->data->SR1, 7);
}
bool I2C::isReceiveBufferEmpty() {
	return !READ_BIT(this->data->SR1, 6);
}

// SR2
bool I2C::isBusy() {
	return READ_BIT(this->data->SR2, 1);
}

// CCR

// TRISE

// FLTR
