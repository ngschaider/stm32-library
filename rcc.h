#pragma once

#include <stdint.h>

typedef struct {
	volatile uint32_t CR;
	volatile uint32_t PLLCFGR;
	volatile uint32_t CFGR;
	volatile uint32_t CIR;
	volatile uint32_t AHB1RSTR;
	volatile uint32_t AHB2RSTR;
	volatile uint32_t AHB3RSTR;
	volatile uint32_t RESERVED0;
	volatile uint32_t APB1RSTR;
	volatile uint32_t APB2RSTR;
	volatile uint32_t RESERVED1;
	volatile uint32_t RESERVED2;
	volatile uint32_t AHB1ENR;
	volatile uint32_t AHB2ENR;
	volatile uint32_t AHB3ENR;
	volatile uint32_t RESERVED3;
	volatile uint32_t APB1ENR;
	volatile uint32_t APB2ENR;
	volatile uint32_t RESERVED4;
	volatile uint32_t RESERVED5;
	volatile uint32_t AHB1LPENR;
	volatile uint32_t AHB2LPENR;
	volatile uint32_t AHB3LPENR;
	volatile uint32_t RESERVED6;
	volatile uint32_t APB1LPENR;
	volatile uint32_t APB2LPENR;
	volatile uint32_t RESERVED7;
	volatile uint32_t RESERVED8;
	volatile uint32_t BDCR;
	volatile uint32_t CSR;
	volatile uint32_t RESERVED9;
	volatile uint32_t RESERVED10;
	volatile uint32_t SSCGR;
	volatile uint32_t PLLI2SCFGR;
} RCC_Data;

class RCC {
private:
	RCC_Data* data;
public:
	RCC();
	void enableGPIOK();
	void enableGPIOJ();
	void enableGPIOI();
	void enableGPIOH();
	void enableGPIOG();
	void enableGPIOF();
	void enableGPIOE();
	void enableGPIOD();
	void enableGPIOC();
	void enableGPIOB();
	void enableGPIOA();
	void enableTimer14();
	void enableTimer13();
	void enableTimer12();
	void enableTimer7();
	void enableTimer6();
	void enableTimer5();
	void enableTimer4();
	void enableTimer3();
	void enableTimer2();
	void enableTimer11();
	void enableTimer10();
	void enableTimer9();
	void enableTimer8();
	void enableTimer1();
	void enableCAN2();
	void enableCAN1();
};
