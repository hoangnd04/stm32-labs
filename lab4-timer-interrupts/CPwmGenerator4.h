/*
 * CPwmGenerator4.h
 *
 *      Author: anhhd
 */

#ifndef CPWMGENERATOR4_H_
#define CPWMGENERATOR4_H_

#include <stdint.h>
#include "mbed.h"

/**
 * Modelliert unter Nutzung des Timer 3 einen Generator für ein
 * PWM-Signal auf PC6. Die Periode ist mit einer Ausgangsfrequenz des
 * Prescalers von ca. 2048 Hz und einem Counter-Modulo von 16*2048 fest
 * auf 16 s eingestellt, das Ein-/ausverhältnis auf 10:6.
 */
class CPwmGenerator4 {
private:
	/**
	 * Konfiguriert PC6 als Alternate Function-Ausgang und selektiert
	 * den von Timer 3/Compare Register 1 generierten Wert als das
	 * auszugebende Signal.
	 */
	void configureGpioPin();

	/**
	 * Konfiguriert den Timer 3 inklusive des Compare Register 1 so,
	 * dass ein Signal wie in der Klassenbeschreibung dargestellt
	 * erzeugt wird.
	 */
	void configureTimer();

	/**
	 *
	 */
	void configureInterrupt();

	/**
	 *
	 */
	void handleInterrupt();

	// Ausgabe des PWM-Signal
	DigitalOut *m_pwmOut;

public:
	CPwmGenerator4(uint16_t period);

	/**
	 * ein Tastgrad zwischen 0 und 100 erstellen
	 *
	 * @param percent      Tastgrad
	 */
	void setDutyCycle(uint8_t percent);

	/**
	 *
	 */
	void setPwmOut (DigitalOut* pin);
};




#endif /* CPWMGENERATOR4_H_ */
