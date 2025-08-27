#include "usart.h"
#include <stdint.h>
#include "utils.h"
#include <exception>

USART::USART(int num) {
	if(num == 1) {
		this->data = (USART_Data*) 0x40011000;
	} else if(num >= 2 && num <= 5) {
		int index = num - 2;
		this->data = (USART_Data*) (0x40004400 + 0x400 * index);
	} else if(num == 6) {
		this->data = (USART_Data*) 0x40011400;
	} else if(num == 7 || num == 8) {
		int index = num - 7;
		this->data = (USART_Data*) (0x4007800 + 0x400 * index);
	}

	this->num = num;
}

bool USART::isTransmitBufferEmpty() {
	return READ_BIT(this->data->SR, 7);
}

bool USART::isTransmissionComplete() {
	return READ_BIT(this->data->SR, 6);
}

bool USART::isReceiveBufferEmpty() {
	return !READ_BIT(this->data->SR, 5);
}

void USART::write(uint8_t data) {
	this->data->DR = data;
}

uint8_t USART::read() {
	return this->data->DR;
}

void USART::setEnabled(bool value) {
	WRITE_BIT(&this->data->CR1, 13, value);
}

void USART::setParity(USART_PARITY parity) {
	uint8_t value = static_cast<uint8_t>(parity);
	WRITE_BIT(&this->data->CR1, 9, value);
}

void USART::setTransmitterEnabled(bool value) {
	WRITE_BIT(&this->data->CR1, 3, value);
}

void USART::setReceiverEnabled(bool value) {
	WRITE_BIT(&this->data->CR1, 2, value);
}

void USART::setClockPolarity(USART_CLOCK_POLARITY polarity) {
	if(this->num == 4 || this->num == 5) {
		throw new std::exception();
	}

	uint8_t value = static_cast<uint8_t>(polarity);
	WRITE_BIT(&this->data->CR2, 10, value);
}

void USART::setClockPhase(USART_CLOCK_PHASE phase) {
	if(this->num == 4 || this->num == 5) {
		throw new std::exception();
	}

	uint8_t value = static_cast<uint8_t>(phase);
	WRITE_BIT(&this->data->CR2, 9, value);
}

void USART::setBaudRate(float baudrate) {
	uint16_t mantissa = (uint16_t) baudrate;
	if(mantissa >= 4096) {
		throw new std::exception();
	}

	float fraction = 16 * (baudrate - mantissa);
	uint16_t rounded = (uint16_t) (fraction + 0.5);

	// NOTE: Bit BRR[4] should only be set when CR1->OVER8 is NOT set
	this->data->BRR = (mantissa << 4) | rounded;
}
