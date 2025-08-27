#include "spi.h"
#include <stdint.h>
#include "utils.h"


SPI::SPI(int num) {
	if(num == 6) {
		this->data = (SPI_Data*) 0x40015400;
	} else if(num == 5) {
		this->data = (SPI_Data*) 0x40015000;
	} else if(num == 4) {
		this->data = (SPI_Data*) 0x40013400;
	} else if(num == 3) {
		this->data = (SPI_Data*) 0x40003C00;
	} else if(num == 2) {
		this->data = (SPI_Data*) 0x40003800;
	} else if(num == 1) {
		this->data = (SPI_Data*) 0x40013000;
	}
	this->num = num;
}

// CR1


void SPI::setBitOrder(BitOrder bitOrder) {
	uint8_t value = static_cast<uint8_t>(bitOrder);

	WRITE_BIT(&this->data->CR1, 7, value);
}
void SPI::setEnabled(bool value) {
	WRITE_BIT(&this->data->CR1, 6, value);
}
void SPI::setBaudRate(SPI_BAUDRATE baudRate) {
	uint8_t value = static_cast<uint8_t>(baudRate);
	WRITE_BIT(&this->data->CR1, 3, READ_BIT(value, 0));
	WRITE_BIT(&this->data->CR1, 4, READ_BIT(value, 1));
	WRITE_BIT(&this->data->CR1, 5, READ_BIT(value, 2));
}
void SPI::setRole(SPI_ROLE role) {
	uint8_t value = static_cast<uint8_t>(role);
	WRITE_BIT(&this->data->CR1, 2, value);
}

void SPI::setMode(uint8_t mode) {
	WRITE_BIT(&this->data->CR1, 0, READ_BIT(mode, 0));
	WRITE_BIT(&this->data->CR1, 1, READ_BIT(mode, 1));
}

// SR
bool SPI::isBusy() {
	return READ_BIT(this->data->SR, 7);
}
bool SPI::isTransmitBufferEmpty() {
	return READ_BIT(this->data->SR, 1);
}
bool SPI::isReceiveBufferEmpty() {
	return !READ_BIT(this->data->SR, 0);
}


// DR
void SPI::write(uint32_t value) {
	this->data->DR = value;
}
uint32_t SPI::read() {
	return this->data->DR;
}

// CRCPR

// RXCRCR

// TXCRCR

// I2SCFGR

// I2SPR
