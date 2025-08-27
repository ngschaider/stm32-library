#pragma once

#include <stdint.h>

typedef struct {
	volatile uint32_t SR;
	volatile uint32_t DR;
	volatile uint32_t BRR;
	volatile uint32_t CR1;
	volatile uint32_t CR2;
	volatile uint32_t CR3;
	volatile uint32_t GTPR;
} USART_Data;

enum class USART_PARITY {
	EVEN = 0,
	ODD = 1,
};

enum class USART_CLOCK_POLARITY {
	IDLE_LOW = 0,
	IDLE_HIGH = 1,
};

enum class USART_CLOCK_PHASE {
	FIRST_TRANSITION = 0,
	SECOND_TRANSITION = 1,
};

class USART {
private:
	int num;
	USART_Data* data;
public:
	USART(int);
	bool isTransmitBufferEmpty();
	bool isTransmissionComplete();
	bool isReceiveBufferEmpty();
	void write(uint8_t);
	uint8_t read();
	void setEnabled(bool);
	void setParity(USART_PARITY);
	void setTransmitterEnabled(bool);
	void setReceiverEnabled(bool);
	void setClockPolarity(USART_CLOCK_POLARITY);
	void setClockPhase(USART_CLOCK_PHASE);
	void setBaudRate(float);

};
