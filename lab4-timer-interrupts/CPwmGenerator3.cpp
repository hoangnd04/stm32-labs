/*
 * CPwmGenerator3.cpp
 *
 *      Author: anhhd
 */

#include "CPwmGenerator3.h"
#include "mbed.h"

void CPwmGenerator3::configureGpioPin() {
	// GPIO-Pin PC6 auf alternate function mode konfigurieren
	MODIFY_REG(GPIOC->MODER, GPIO_MODER_MODE6, 2 << GPIO_MODER_MODE6_Pos);

	// PC6 in altenate function 2 konfigurieren
	MODIFY_REG(GPIOC->AFR[0], GPIO_AFRL_AFSEL6,
			GPIO_AF2_TIM3 << GPIO_AFRL_AFSEL6_Pos);

	// PW1 konfigurieren
	MODIFY_REG(TIM3->CCMR1, TIM_CCMR1_OC1M, 6 << TIM_CCMR1_OC1M_Pos);

	// Ausgabe des OC1REF einschalten
	SET_BIT(TIM3->CCER, TIM_CCER_CC1E);
}

void CPwmGenerator3::configureTimer() {
	// Prescaler auf berechneten Wert für ca. 2048 Hz output setzen
	TIM3->PSC = 84 - 1;

	// Update-Event bit setzen
	SET_BIT(TIM3->EGR, TIM_EGR_UG);

	// UIF, das im SR gesetzt wird, löschen
	CLEAR_BIT(TIM3->SR, TIM_SR_UIF);

	// Timer starten
	SET_BIT(TIM3->CR1, TIM_CR1_CEN);
}

void CPwmGenerator3::setDutyCycle(uint8_t percent) {
	// Tastgrad größer 100 wird als 100 behandelt
	if (percent > 100) {
		percent = 100;
	}

	// CCR1 wird einen neuen Wert (PWM) zugewiesen
	WRITE_REG(TIM3->CCR1, (TIM3->ARR + 1) * percent / 100);
}

CPwmGenerator3::CPwmGenerator3(uint16_t period) {
	// Timer mit Takt versorgen, sonst ist eine Konfiguration nicht möglich.
	RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;

	// Verwendete Peripheriegeräte konfigurieren.
	configureGpioPin();
	configureTimer();
	TIM3->ARR= period-1;

	// Generiere ein Signal mit festem Tastgrad
	setDutyCycle(0);
}


