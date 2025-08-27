#include "rcc.h"
#include "utils.h"

RCC::RCC() {
	this->data = (RCC_Data*) 0x40023800;
}

void RCC::enableGPIOK() {
	SET_BIT(&this->data->AHB1ENR, 10);
}

void RCC::enableGPIOJ() {
	SET_BIT(&this->data->AHB1ENR, 9);
}

void RCC::enableGPIOI() {
	SET_BIT(&this->data->AHB1ENR, 8);
}

void RCC::enableGPIOH() {
	SET_BIT(&this->data->AHB1ENR, 7);
}

void RCC::enableGPIOG() {
	SET_BIT(&this->data->AHB1ENR, 6);
}

void RCC::enableGPIOF() {
	SET_BIT(&this->data->AHB1ENR, 5);
}

void RCC::enableGPIOE() {
	SET_BIT(&this->data->AHB1ENR, 4);
}

void RCC::enableGPIOD() {
	SET_BIT(&this->data->AHB1ENR, 3);
}

void RCC::enableGPIOC() {
	SET_BIT(&this->data->AHB1ENR, 2);
}

void RCC::enableGPIOB() {
	SET_BIT(&this->data->AHB1ENR, 1);
}

void RCC::enableGPIOA() {
	SET_BIT(&this->data->AHB1ENR, 0);
}

void RCC::enableTimer14() {
	SET_BIT(&this->data->APB1ENR, 8);
}

void RCC::enableTimer13() {
	SET_BIT(&this->data->APB1ENR, 7);
}

void RCC::enableTimer12() {
	SET_BIT(&this->data->APB1ENR, 6);
}

void RCC::enableTimer7() {
	SET_BIT(&this->data->APB1ENR, 5);
}

void RCC::enableTimer6() {
	SET_BIT(&this->data->APB1ENR, 4);
}

void RCC::enableTimer5() {
	SET_BIT(&this->data->APB1ENR, 3);
}

void RCC::enableTimer4() {
	SET_BIT(&this->data->APB1ENR, 2);
}

void RCC::enableTimer3() {
	SET_BIT(&this->data->APB1ENR, 1);
}

void RCC::enableTimer2() {
	SET_BIT(&this->data->APB1ENR, 0);
}

void RCC::enableTimer11() {
	SET_BIT(&this->data->APB2ENR, 18);
}

void RCC::enableTimer10() {
	SET_BIT(&this->data->APB2ENR, 17);
}

void RCC::enableTimer9() {
	SET_BIT(&this->data->APB2ENR, 16);
}

void RCC::enableTimer8() {
	SET_BIT(&this->data->APB2ENR, 1);
}

void RCC::enableTimer1() {
	SET_BIT(&this->data->APB2ENR, 0);
}

void RCC::enableCAN2() {
	SET_BIT(&this->data->APB1ENR, 26);
}

void RCC::enableCAN1() {
	SET_BIT(&this->data->APB1ENR, 25);
}

