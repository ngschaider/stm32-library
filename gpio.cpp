#include "gpio.h"
#include "utils.h"
#include <exception>

GPIO::GPIO(GPIO_PORT port, int pin) {
	uint8_t value = static_cast<uint8_t>(port);
	this->data = (GPIO_Data*) (0x40020000 + 0x0400 * value);
	this->pin = pin;
	this->polarity = GPIO_POLARITY::ACTIVE_HIGH;
}

void GPIO::setPolarity(GPIO_POLARITY polarity) {
	this->polarity = polarity;
}

GPIO_POLARITY GPIO::getPolarity() {
	return this->polarity;
}

void GPIO::setMode(GPIO_MODE mode) {
	uint8_t value = static_cast<uint8_t>(mode);
	WRITE_BIT(&this->data->MODER, this->pin * 2, READ_BIT(value, 0));
	WRITE_BIT(&this->data->MODER, this->pin * 2 + 1, READ_BIT(value, 1));
}

GPIO_MODE GPIO::getMode() {
	uint8_t value = READ_BIT(this->data->MODER, this->pin * 2) << 1 | READ_BIT(this->data->MODER, this->pin * 2 + 1);
	return static_cast<GPIO_MODE>(value);
}

void GPIO::setOutputType(GPIO_OUTPUT_TYPE type) {
	uint8_t value = static_cast<uint8_t>(type);
	WRITE_BIT(&this->data->OTYPER, this->pin, value);
}

void GPIO::setOutputSpeed(GPIO_OUTPUT_SPEED speed) {
	uint8_t value = static_cast<uint8_t>(speed);
	WRITE_BIT(&this->data->OSPEEDR, this->pin * 2, READ_BIT(value, 0));
	WRITE_BIT(&this->data->OSPEEDR, this->pin * 2 + 1, READ_BIT(value, 1));
}

void GPIO::setPullUpDown(GPIO_PULL_UP_DOWN pullUpDown) {
	uint8_t value = static_cast<uint8_t>(pullUpDown);
	WRITE_BIT(&this->data->PUPDR, this->pin * 2, READ_BIT(value, 0));
	WRITE_BIT(&this->data->PUPDR, this->pin * 2 + 1, READ_BIT(value, 1));
}

bool GPIO::read() {
	if(this->getMode() != GPIO_MODE::INPUT && this->getMode() != GPIO_MODE::ANALOG) {
		throw new std::exception();
	}

	bool value = READ_BIT(this->data->IDR, this->pin);
	if(this->polarity == GPIO_POLARITY::ACTIVE_HIGH) {
		return value;
	} else if(this->polarity == GPIO_POLARITY::ACTIVE_LOW) {
		return !value;
	} else {
		throw new std::exception();
	}
}

void GPIO::write(bool value) {
	if(this->getMode() != GPIO_MODE::OUTPUT) {
		throw new std::exception();
	}

	if(this->polarity == GPIO_POLARITY::ACTIVE_HIGH) {
		WRITE_BIT(&this->data->ODR, this->pin, value);
	} else if(this->polarity == GPIO_POLARITY::ACTIVE_LOW) {
		WRITE_BIT(&this->data->ODR, this->pin, !value);
	} else {
		throw new std::exception();
	}
}

void GPIO::toggle() {
	TOGGLE_BIT(&this->data->ODR, this->pin);
}

void GPIO::lockPort() {
	uint16_t lckr = this->data->LCKR; // read LCKR and drop bits 16:31
	this->data->LCKR = (1 << 16) | lckr; // write LCKR with bit 16 set
	this->data->LCKR = lckr; // write LCKR with bit 16 NOT set
	this->data->LCKR = (1 << 16) | lckr; // write LCKR with bit 16 set
	this->data->LCKR; // read once
}

bool GPIO::isPortLocked() {
	return READ_BIT(this->data->LCKR, 16);
}

void GPIO::setAlternateFunction(AlternateFunction af) {
	uint8_t value = static_cast<uint8_t>(af);

	volatile uint32_t* reg = this->pin <= 7 ? &this->data->AFRL : &this->data->AFRH;
	int nibbleNr = this->pin > 7 ? this->pin - 8 : this->pin;

	for(int i = 0; i < 4; i++) {
		WRITE_BIT(reg, nibbleNr * 4 + i, READ_BIT(value, i));
	}
}
