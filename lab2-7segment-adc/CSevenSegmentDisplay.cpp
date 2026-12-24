/*
 * CSevenSegmentDisplay.cpp
 *
 *  Created on: 18.10.2020
 *      Author: mnl
 */

#include "CSevenSegmentDisplay.h"

//Tragen Sie hier (statt der 0) die Werte aus dem von Ihnen
// in der Vorbereitung erstellten Array mit Segment-Mustern ein.
uint8_t CSevenSegmentDisplay::patterns[] = { 0b11010111, 0b00010001, 0b10001111,
		0b10011011, 0b01011001, 0b11011010, 0b11011110, 0b10010001, 0b11011111,
		0b11011011, 0b11011101, 0b01011110, 0b11000110, 0b00011111, 0b11001110,
		0b11001100 };

CSevenSegmentDisplay::CSevenSegmentDisplay(
		CShiftRegisterOutputExtender *ssdSegments, DigitalOut *digits[4]) {
	// Übergebene Werte in Attributen speichern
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
}

void CSevenSegmentDisplay::activateNextDigit() {
	// Implementieren Sie hier den in der Vorbereitung am Ende
	// von Abschnitt 2.3 "Optimierung der Anzahl benötigter uC-Ausgänge"
	// beschriebenen Algorithmus zum Aktivieren der nächsten Anzeigestelle
	uint8_t segmentPattern;

	// Die Anzeigestelle „n“ wird ausgeschaltet
	*m_digits[m_activeDigit] = 0;

	// „n“ um 1 erhöhen
	m_activeDigit = (m_activeDigit + 1) % 4;

	// Die Daten, die im Schiebregister geschoben werden, Segment-Muster für
	// die neue Anzeigestelle bestimmen
	segmentPattern = patterns[m_values[m_activeDigit]];

	// Prüfen, ob der Dezimalpunkt im zulässigen Bereich liegt
	if (m_decimalPoint >= 0 && m_decimalPoint <= 3
			&& m_decimalPoint == m_activeDigit) {
		segmentPattern |= 0x20;
	}

	// Das „Segment-Muster“ für die Anzeigestelle „(n + 1) % 4“ wird in das
	// Schieberegister übertragen.
	m_ssdSegments->prepareOutput(~segmentPattern);

	// Die Werte für das neue „Segment-Muster“ werden in das Pufferregister
	// übernommen
	m_ssdSegments->updateOutput();

	// Die Anzeigestelle „n“ wird eingeschaltet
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
	// Der Dezimalpunkt liegt nicht im zulaessigen Bereich
	if (digit < 0 || digit > 3) {
		// Kein Dezimalpunkt anzeigen
		m_decimalPoint = -1;
	} else {
		// Dezimalpunkt an der angegebenen Stelle anzeigen
		m_decimalPoint = digit;
	}
}

void CSevenSegmentDisplay::setValue(int value) {
	// kein Dezimalpunkt
	m_decimalPoint = -1;

	// Ist der Wert negativ oder größer als 9999
	if (value < 0 || value > 9999) {
		for (int i = 0; i <= 3; ++i) {
			// EEEE" anzeigen
			operator[](i) = 14;
		}
	}

	// Liegt der Wert im Intervall [0,9]
	else if (value >= 0 && value <= 9) {
		operator[](0) = 0;
		operator[](1) = 0;
		operator[](2) = 0;
		operator[](3) = value;
	}

	// Liegt der Wert im Intervall [10,99]
	else if (value > 9 && value <= 99) {
		operator[](0) = 0;
		operator[](1) = 0;
		operator[](2) = value / 10;
		operator[](3) = value % 10;
	}

	// Liegt der Wert im Intervall [100,999]
	else if (value > 99 && value <= 999) {
		operator [](0) = 0;
		operator[](1) = value / 100;
		operator[](2) = (value / 10) % 10;
		operator[](3) = value % 10;
	}

	// Liegt der Wert im Intervall [1000,9999]
	else if (value > 999 && value <= 9999) {
		operator[](0) = value / 1000;
		operator[](1) = (value / 100) % 10;
		operator[](2) = ((value / 10) % 100) % 10;
		operator[](3) = value % 10;
	}
}
CSevenSegmentDisplay& CSevenSegmentDisplay::operator =(float value) {
	setValue(value);
	return *this;
}
CSevenSegmentDisplay& CSevenSegmentDisplay::operator =(int value) {
	setValue(value);
	return *this;
}
void CSevenSegmentDisplay::setValue(float value) {
	// Werte kleiner 0,001 werden 0,000 angezeigt
	if (value < 0.001) {
		for (int i = 3; i >= 0; --i) {
			operator[](i) = 0;
		}
		setDecimalPoint(0);
		return;
	}

	// Werte größer als 9999 als "EEEE" anzeigen
	if (value < 0.0 || value > 9999.0) {
		for (int i = 3; i >= 0; --i) {
			operator[](i) = 14; //E
		}
		setDecimalPoint(-1);
		return;
	}

	// Anzahl der Ziffern vor dem Komma
	int numberIntegral = (int) log10(value) + 1;
	if (numberIntegral < 1) {
		numberIntegral = 1;
	}

	// Anzahl der Ziffern nach dem Komma
	int numberDecimal = 4 - numberIntegral;

	// den Wert des value ohne Komma anzeigen
	int valueNoPoint = (int) (value * pow(10, numberDecimal) + 0.5f);
	setValue(valueNoPoint);

	// die Position des Dezimalpunktes bestimmen
	setDecimalPoint(numberIntegral - 1);
}
