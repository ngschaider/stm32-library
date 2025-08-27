#pragma once

#include <stdint.h>

typedef struct {
	volatile uint32_t CR1;
	volatile uint32_t CR2;
	volatile uint32_t SR;
	volatile uint32_t DR;
	volatile uint32_t CRCPR;
	volatile uint32_t RXCRCR;
	volatile uint32_t TXCRCR;
	volatile uint32_t I2SCFGR;
	volatile uint32_t I2SPR;
} SPI_Data;


enum class BitOrder {
	MSB_FIRST,
	LSB_FIRST,
};

enum class SPI_BAUDRATE {
	FPCLK_DIV2,
	FPCLK_DIV4,
	FPCLK_DIV8,
	FPCLK_DIV16,
	FPCLK_DIV32,
	FPCLK_DIV64,
	FPCLK_DIV128,
	FPCLK_DIV256,
};

enum class SPI_ROLE {
	SLAVE,
	MASTER
};

class SPI {
private:
	SPI_Data* data;
	int num;
public:
	SPI(int);

	void setBitOrder(BitOrder);
	void setEnabled(bool);
	void setBaudRate(SPI_BAUDRATE);
	void setRole(SPI_ROLE);
	void setMode(uint8_t);
	bool isBusy();
	bool isTransmitBufferEmpty();
	bool isReceiveBufferEmpty();
	void write(uint32_t);
	uint32_t read();
};
