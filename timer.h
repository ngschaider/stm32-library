#pragma once

#include <stdint.h>

enum class CaptureComparePolarity {
	ACTIVE_HIGH = 0,
	ACTIVE_LOW = 1,
	NONINVERTED_RISING = 0,
	INVERTED_FALLING = 1,
	RESERVED = 0b10,
	NONINVERTED_BOTH = 0b11,
};

enum class OutputCompareMode {
	FROZEN,
	HIGH_ON_MATCH,
	LOW_ON_MATCH,
	TOGGLE_ON_MATCH,
	FORCE_LOW,
	FORCE_HIGH,
	PWM1,
	PWM2,
};

enum class TimerFilterDivision {
	SAME,
	DOUBLE,
	QUAD,
	RESERVED
};

enum class TimerAlignment {
	EDGE,
	CENTER_IFDOWN,
	CENTER_IFUP,
	CENTER_IFUPDOWN
};

typedef struct {
	volatile uint32_t CR1;
	volatile uint32_t CR2; // Only available on Timer 1, 2-5, 8
	volatile uint32_t SMCR; // n/a on Timer 6, 7
	volatile uint32_t DIER;
	volatile uint32_t SR;
	volatile uint32_t EGR;
	volatile uint32_t CCMR1; // n/a on Timer 6, 7
	volatile uint32_t CCMR2; // Only available on Timer 1, 2-5, 8 // n/a on Timer 6, 7
	volatile uint32_t CCER; // n/a on Timer 6, 7
	volatile uint32_t CNT; // bits are different on Timer 2, 5
	volatile uint32_t PSC;
	volatile uint32_t ARR; // bits are different on Timer 2, 5
	volatile uint32_t RCR; // Only available on Timer 1, 8
	volatile uint32_t CCR1; // bits are different on Timer 2, 5 // n/a on Timer 6, 7
	volatile uint32_t CCR2; // Only available on Timer 1, 8, 9, 12 // bits are different on Timer 2, 5
	volatile uint32_t CCR3; // Only available on Timer 1, 2-5, 8 // bits are different on Timer 2, 5
	volatile uint32_t CCR4; // Only available on Timer 1, 2-5, 8 // bits are different on Timer 2, 5
	volatile uint32_t BDTR; // Only available on Timer 1, 8
	volatile uint32_t DCR; // Only available on Timer 1, 2-5, 8
	volatile uint32_t DMAR; // Only available on Timer 1, 2-5, 8
	volatile uint32_t OR; // Only available on Timer 2, 5 // bits differ between Timer 2, 5
} Timer_Data;

enum class CaptureCompare12Direction {
	OUTPUT,
	INPUT_TI2,
	INPUT_TI1,
	INPUT_TRC,
};

enum class CaptureCompare34Direction {
	OUTPUT,
	INPUT_TI3,
	INPUT_TI4,
	INPUT_TRC,
};

enum class TimerDirection {
	UP,
	DOWN,
};

enum class InputCaptureFilter {
	FDTS_N1,
	FCK_INT_N2,
	FCK_INT_N4,
	FCK_INT_N8,
	FDTS2_N6,
	FDTS2_N8,
	FDTS4_N6,
	FDTS4_N8,
	FDTS8_N6,
	FDTS8_N8,
	FDTS16_N5,
	FDTS16_N6,
	FDTS16_N8,
	FDTS32_N5,
	FDTS32_N6,
	FDTS32_N8,
};

enum class InputCapturePrescaler {
	NONE,
	N2,
	N4,
	N8,
};

enum class BreakPolarity {
	ACTIVE_LOW,
	ACTIVE_HIGH,
};

class Timer {
private:
	Timer_Data* data;
	int num;
public:
	Timer(int);

	// CR1
	void setFilterDivision(TimerFilterDivision);
	void setAutoReloadPreload(bool);
	void setAlignment(TimerAlignment);
	TimerAlignment getAlignment();
	void setDirection(TimerDirection);
	void setOnePulseMode(bool);
	void setEnabled(bool);
	bool getEnabled();

	// EGR
	void reset();

	// CCMR1
		// Channel 2
	void setCaptureCompare2Direction(CaptureCompare12Direction);
	CaptureCompare12Direction getCaptureCompare2Direction();

			// Output Compare 2
	void setOutputCompare2Mode(OutputCompareMode);
	void enableOutputCompare2Preload(bool);
	void disableOutputCompare2Preload(bool);
	bool isOutputCompare2Enabled();
			// Input Capture 2
	void setInputCapture2Filter(InputCaptureFilter);
	void setInputCapture2Prescaler(InputCapturePrescaler);
	bool isInputCapture2Enabled();
		// Channel 1
	void setCaptureCompare1Direction(CaptureCompare12Direction);
	CaptureCompare12Direction getCaptureCompare1Direction();
			// Output Compare 1
	void setOutputCompare1Mode(OutputCompareMode);
	void enableOutputCompare1Preload(bool);
	void disableOutputCompare1Preload(bool);
	bool isOutputCompare1Enabled();
			// Input Capture 1
	void setInputCapture1Filter(InputCaptureFilter);
	void setInputCapture1Prescaler(InputCapturePrescaler);
	bool isInputCapture1Enabled();

	// CCMR2
		// Channel 4
	void setCaptureCompare4Direction(CaptureCompare34Direction);
	CaptureCompare34Direction getCaptureCompare4Direction();
			// Output Compare 4
	void setOutputCompare4Mode(OutputCompareMode);
	void enableOutputCompare4Preload(bool);
	void disableOutputCompare4Preload(bool);
	bool isOutputCompare4Enabled();
			// Input Capture 4
	void setInputCapture4Filter(InputCaptureFilter);
	void setInputCapture4Prescaler(InputCapturePrescaler);
	bool isInputCapture4Enabled();
		// Channel 3
	void setCaptureCompare3Direction(CaptureCompare34Direction);
	CaptureCompare34Direction getCaptureCompare3Direction();
			// Output Compare 3
	void setOutputCompare3Mode(OutputCompareMode);
	void enableOutputCompare3Preload(bool);
	void disableOutputCompare3Preload(bool);
	bool isOutputCompare3Enabled();
			// Input Capture 3
	void setInputCapture3Filter(InputCaptureFilter);
	void setInputCapture3Prescaler(InputCapturePrescaler);
	bool isInputCapture3Enabled();

	// CCER
	void setCaptureCompare4Polarity(CaptureComparePolarity);
	void setCaptureCompare4Enabled(bool);
	bool isCaptureCompare4Enabled();
	void setCaptureCompare3Polarity(CaptureComparePolarity);
	void setCaptureCompare3Enabled(bool);
	bool isCaptureCompare3Enabled();
	void setCaptureCompare2Polarity(CaptureComparePolarity);
	void setCaptureCompare2Enabled(bool);
	bool isCaptureCompare2Enabled();
	void setCaptureCompare1Polarity(CaptureComparePolarity);
	void setCaptureCompare1Enabled(bool);
	bool isCaptureCompare1Enabled();

	// CNT
	void setCounterValue(uint16_t);
	uint16_t getCounterValue(uint16_t);

	// PSC
	void setPrescaler(uint16_t);

	// ARR
	void setAutoReloadValue(uint16_t);
	uint16_t getAutoReloadValue();

	// RCR
	void setRepetitionCounterValue(uint8_t);
	uint8_t getRepetitionCounterValue();

	// CCR1
	void setCaptureCompare1Value(uint16_t);
	uint16_t getCaptureCompare1Value();

	// CCR2
	void setCaptureCompare2Value(uint16_t);
	uint16_t getCaptureCompare2Value();

	// CCR3
	void setCaptureCompare3Value(uint16_t);
	uint16_t getCaptureCompare3Value();

	// CCR4
	void setCaptureCompare4Value(uint16_t);
	uint16_t getCaptureCompare4Value();

	// BDTR
	void setMainOutputEnabled(bool);
	bool getMainOutputEnabled();
	void setAutomaticOutputEnable(bool);
	bool getAutomaticOutputEnable();
	void setBreakPolarity(BreakPolarity);
	BreakPolarity getBreakPolarity();
	void setBreakEnabled(bool);
	bool getBreakEnabled();
	//void setOffStateRun(OffState offState);
	//OffState getOffStateRun();
	//void setOffStateIdle(OffState offState),
	//OffState getOffStateIdle();
	void setLock(int level);
	int getLock();
	void setDeadtime(uint8_t);

	// OR
	void enableRemappingHSERTC();
	void disableRemappingHSERTC();
};
