#pragma once

#include <stdint.h>

typedef struct {
	volatile uint32_t MODER;
	volatile uint32_t OTYPER;
	volatile uint32_t OSPEEDR;
	volatile uint32_t PUPDR;
	volatile uint32_t IDR;
	volatile uint32_t ODR;
	volatile uint32_t BSRR;
	volatile uint32_t LCKR;
	volatile uint32_t AFRL;
	volatile uint32_t AFRH;
} GPIO_Data;


enum class GPIO_POLARITY {
	ACTIVE_HIGH = 0,
	ACTIVE_LOW = 1,
};

enum class GPIO_PORT {
	A, B, C, D, E, F, G, H, I, J, K
};

enum class GPIO_MODE {
	INPUT, // 0b00
	OUTPUT, // 0b01
	ALTERNATE_FUNCTION, // 0b10
	ANALOG, // 0b11
};

enum class GPIO_OUTPUT_TYPE {
	PUSH_PULL, // 0
	OPEN_DRAIN, // 1
};

enum class GPIO_OUTPUT_SPEED {
	LOW_SPEED, // 0b00
	MEDIUM_SPEED, // 0b01
	HIGH_SPEED, // 0b10
	VERY_HIGH_SPEED, // 0b11
};

enum class GPIO_PULL_UP_DOWN {
	NONE, // 0b00
	PULL_UP, // 0b01
	PULL_DOWN, // 0b10
	RESERVED, // 0b11
};

enum class AlternateFunction {
	SYS = 0,
	TIM1_TIM2 = 1,
	TIM3_TIM4_TIM5 = 2,
	TIM8_TIM9_TIM10_TIM11 = 3,
	I2C1_I2C2_I2C3 = 4,
	SPI1_SPI2_I2S2_I2S2ext = 5,
	SPI3_I2Sext_I2S3 = 6,
	USART1_USART2_USART3_I2S3ext = 7,
	UART4_UART5_USART6 = 8,
	CAN1_CAN2 = 8,
	TIM12_TIM13_TIM14 = 9,
	OTGFS_OTGHS = 10,
	ETH = 11,
	FSMC_SDIO_OTGFS = 12,
	DCMI = 13,
	AF14 = 14,
	AF15 = 15,
};

class GPIO {
private:
	GPIO_Data* data;
	int pin;
	GPIO_POLARITY polarity;
public:
	GPIO(GPIO_PORT, int);
	void setPolarity(GPIO_POLARITY polarity);
	GPIO_POLARITY getPolarity();
	void setMode(GPIO_MODE);
	GPIO_MODE getMode();
	void setOutputType(GPIO_OUTPUT_TYPE);
	void setOutputSpeed(GPIO_OUTPUT_SPEED);
	void setPullUpDown(GPIO_PULL_UP_DOWN);
	void setAlternateFunction(AlternateFunction);
	bool read();
	void write(bool);
	void toggle();
	void lockPort();
	bool isPortLocked();
};
