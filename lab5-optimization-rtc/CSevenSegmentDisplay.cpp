/*
 * CSevenSegmentDisplay.cpp
 *
 *  Created on: 18.10.2020
 *      Author: mnl
 */

#include "CSevenSegmentDisplay.h"

// ToDo: Tragen Sie hier (statt der 0) die Werte aus dem von Ihnen
// in der Vorbereitung erstellten Array mit Segment-Mustern ein.
uint8_t CSevenSegmentDisplay::patterns[] = { 0b11010111, 0b00010001, 0b10001111,
		0b10011011, 0b01011001, 0b11011010, 0b11011110, 0b10010001, 0b11011111,
		0b11011011, 0b11011101, 0b01011110, 0b11000110, 0b00011111, 0b11001110,
		0b11001100 };
CSevenSegmentDisplay *CSevenSegmentDisplay::m_instance = nullptr;
CSevenSegmentDisplay::CSevenSegmentDisplay(
		CShiftRegisterOutputExtender *ssdSegments, DigitalOut *digits[4]) {
	// Übergeben Werte in Attribten speichern
	m_ssdSegments = ssdSegments;
	for (int digit = 0; digit < 4; digit++) {
		m_digits[digit] = digits[digit];
	}

	// Array mit anzuzeigenden Ziffern initialisieren
	for (int digit = 0; digit < 4; digit++) {
		m_values[digit] = 0;
	}

	// Als Startzustand wird Stelle 0 aktiviert und alle Segmente werden
	// ausgeschaltet.
	*m_digits[0] = 1;
	for (int digit = 1; digit < 4; digit++) {
		*m_digits[digit] = 0;
	}
	m_activeDigit = 0;
	*m_ssdSegments = 0xff;
	m_decimalPoint = -1;

	m_instance = this;
	initTimer();
}

void CSevenSegmentDisplay::activateNextDigit() {
	// ToDo: Implementieren Sie hier den in der Vorbereitung am Ende
	// von Abschnitt 2.3 "Optimierung der Anzahl benötigter uC-Ausgänge"
	// beschriebenen Algorithmus zum Aktivieren der nächsten Anzeigestelle

	uint8_t segmentPattern;
	// Die Anzeigestelle „n“ wird ausgeschaltet
	*m_digits[m_activeDigit] = 0;
	//„n“ wird  um 1 erhoeht
	m_activeDigit = (m_activeDigit + 1) % 4;
	//uint8_t segmentPattern= patterns[m_values[(m_activeDigit + 1) % 4]];
	// Die Daten, die im Schiebregister geschoben werden, mussen segment fur 0..9 sein
	segmentPattern = patterns[m_values[m_activeDigit]];
	// Prufen, ob die Stelle des Dezimalpunkt im zulassigen Bereich liegt
	if (m_decimalPoint >= 0 && m_decimalPoint <= 3
			&& m_decimalPoint == m_activeDigit) {
		segmentPattern |= 0x20;
	}
	//Das „Segment-Muster“ für die Anzeigestelle „(n + 1) % 4“ wird in das Schieberegister
	//übertragen.
	m_ssdSegments->prepareOutput(~segmentPattern);
	//Die Werte für das neue „Segment-Muster“ werden in das Pufferregister übernommen
	m_ssdSegments->updateOutput();
	//Die Anzeigestelle „n“ wird eingeschaltet
	*m_digits[m_activeDigit] = 1;

}

uint8_t& CSevenSegmentDisplay::operator[](int position) {
	static uint8_t dummy = 0;
	if (position < 0 || position > 3) {
		return dummy;
	}
	return m_values[position];
}

void CSevenSegmentDisplay::setDecimalPoint(int digit) {
	if (digit < 0 || digit > 3) {
		// kein Dezimalpunkt anzeigen
		m_decimalPoint = -1;
	} else {
		// Dezimalpunkt an entsprechender Stelle
		m_decimalPoint = digit;
	}
}

void CSevenSegmentDisplay::setValue(int value) {
	if (value < 0 || value > 9999) {
		for (int i = 0; i <= 3; ++i) {
			operator[](i) = 14;
		}
		m_decimalPoint = -1;
	} else if (value >= 0 && value <= 9) {
		operator[](0) = 0;
		operator[](1) = 0;
		operator[](2) = 0;
		operator[](3) = value;
	} else if (value > 9 && value <= 99) {
		operator[](0) = 0;
		operator[](1) = 0;
		operator[](2) = value / 10;
		operator[](3) = value % 10;
	} else if (value > 99 && value <= 999) {
		operator [](0) = 0;
		operator[](1) = value / 100;
		operator[](2) = (value / 10) % 10;
		operator[](3) = value % 10;
	} else if (value > 999 && value <= 9999) {
		operator[](0) = value / 1000;
		operator[](1) = (value / 100) % 10;
		operator[](2) = ((value / 10) % 100) % 10;
		operator[](3) = value % 10;
	}
}

void CSevenSegmentDisplay::setValue(float value) {
	// Werte kleiner 0,001 wird 0,000 angezeigt
	if (value < 0.001) {
		for (int i = 3; i >= 0; --i) {
			operator[](i) = 0;
		}
		setDecimalPoint(0);
		return;
	}
	if (value < 0.0 || value > 9999.0) {
		for (int i = 3; i >= 0; --i) {
			operator[](i) = 14; //E
		}
		setDecimalPoint(-1);
		return;
	}
	// Anzahl der Ziffern vor dem Komma
	int numberIntegral = (int) log10(value) + 1;
	if (numberIntegral < 1)
		numberIntegral = 1;
	// Anzahl der Ziffern nach der Komma
	int numberDecimal = 4 - numberIntegral;
	// die Position des Dezimalpunktes bestimmen
	setDecimalPoint(numberIntegral - 1);
	// den Wert des value ohne Komma anzeigen
	int valueNoPoint = (int) (value * pow(10, numberDecimal));
	setValue(valueNoPoint);
}

CSevenSegmentDisplay& CSevenSegmentDisplay::operator =(int value) {
	setValue(value);
	return *this;
}
CSevenSegmentDisplay& CSevenSegmentDisplay::operator =(float value) {
	setValue(value);
	return *this;
}

void CSevenSegmentDisplay::initTimer() {
	// Timer mit Takt versorgen, sonst ist eine Konfiguration nicht möglich.
	SET_BIT(RCC->APB2ENR, RCC_APB2ENR_TIM10EN);
	TIM10->PSC = 84 - 1;
	// t_UIF = 5000 us, CK_CNT = 84*10^6/84 = 1MHz => ARR = t_UIF * CK_CNT -1
	TIM10->ARR = 5000 - 1;
	// Update-event erzwingen
	SET_BIT(TIM10->EGR, TIM_EGR_UG);
	// Trash Flag löschen
	CLEAR_BIT(TIM10->SR, TIM_SR_UIF);
	// Counter fur TIM10 aktivieren
	SET_BIT(TIM10->CR1, TIM_CR1_CEN);
	//NVIC enable
	__NVIC_EnableIRQ(TIM1_UP_TIM10_IRQn);
	SET_BIT(TIM10->DIER, TIM_DIER_UIE);
	SET_BIT(TIM10->DIER, TIM_DIER_CC1IE);

}

void TIM1_UP_TIM10_IRQHandler() {
	// Test, ob Update-Flag gesetzt ist'
	if (READ_BIT(TIM10->SR, TIM_SR_UIF)) {
		// Update-Flag zurucksetzen
		CLEAR_BIT(TIM10->SR, TIM_SR_UIF);
		CSevenSegmentDisplay::m_instance->activateNextDigit();
	}
	// Test, ob Capture/Compare Flag gesetzt ist
	if (READ_BIT(TIM10->SR, TIM_SR_CC1IF)) {
		// Capture/Compare Flag zurucksetzen
		CLEAR_BIT(TIM10->SR, TIM_SR_CC1IF);
	}
}
void CSevenSegmentDisplay::setBrightness(int percent) {
	//die Helligkeit werden zwischen 5% und 100% eingestellt
	// Argumente kleiner 5 werden wie 5 behandelt, Argumente größer 100 wie 100
	if (percent < 5) {
		percent = 5;
	}
	if (percent > 100) {
		percent = 100;
	}
	// Weist die "CApture/Compare Register 1" einen Wert zu,der das Verhältnis des eingeschalteten Display-Zeit
	// im jedem Zyklus bestimmt => PWM-dimming
	WRITE_REG(TIM10->CCR1, (TIM10->ARR*percent)/100);
}
int CSevenSegmentDisplay::getBrightness() {
	if ((TIM10->CCR1 * 100) / (TIM10->ARR) >= 100) {
		return (int) ((TIM10->CCR1 * 100) / (TIM10->ARR));
	} else
		return (int) ((TIM10->CCR1 * 100) / (TIM10->ARR) + 1);
}
void CSevenSegmentDisplay::turnoffSegment() {
	*m_digits[m_activeDigit] = 0;
}

