#pragma once

#include <stdint.h>

typedef struct {
	volatile uint32_t CR1;
	volatile uint32_t CR2;
	volatile uint32_t OAR1;
	volatile uint32_t OAR2;
	volatile uint32_t DR;
	volatile uint32_t SR1;
	volatile uint32_t SR2;
	volatile uint32_t CCR;
	volatile uint32_t TRISE;
	volatile uint32_t FLTR;
} I2C_Data;

class I2C {
private:
	I2C_Data* data;
public:
	I2C(int num);

	void enableACK();
	void disableACK();
	void start();
	void stop();
	void setEnabled(bool value);
	void setFrequency(int freqMHz);
	void setAddress(uint8_t address);
	void write(uint8_t value);
	uint8_t read();
	bool isTransmitBufferEmpty();
	bool isReceiveBufferEmpty();
	bool isBusy();
};
