/*
 * CShiftRegisterOutputExtender.cpp
 *
 *  Created on: 17.10.2020
 *      Author: mnl
 */

#include "CShiftRegisterOutputExtender.h"

CShiftRegisterOutputExtender::CShiftRegisterOutputExtender(
		DigitalOut *serialData, DigitalOut *shiftRegisterClock,
		DigitalOut *bufferRegisterClock) {
	m_serialData = serialData;
	m_shiftRegisterClock = shiftRegisterClock;
	m_bufferRegisterClock = bufferRegisterClock;
	m_preparedOutput = 0;
	m_currentOutput = 0;
}

void CShiftRegisterOutputExtender::prepareOutput(uint8_t value) {
	// Schieben Sie den übergebenen Wert durch Ansteuern
	// von m_serialData und m_shiftRegisterClock in einer
	// Schleife (!) in das Schieberegister.
	// Speichern Sie den Wert außerdem in m_preparedOutput, damit
	// Sie ihn in updateOutput nach m_currentOutput übernehmen können.
	// Schieben Sie den Wert so in das Schieberegister, dass das
	// höchstwertige Bit (b7) später an QH ausgegeben wird und das
	// niederwertigste Bit (b0) an QA.

	// SRCLK auf 0 setzen
	*m_shiftRegisterClock = 0;
	for (int i = 7; i >= 0; i--) {
		// SER auf das Bit an der Stelle "i" von "value" setzen
		*m_serialData = (value >> i) & 0x01;

		// Bei positiver Flanke von SRCLK werden Daten um 1 Stelle schieben
		*m_shiftRegisterClock = 1;

		// SRBLK auf 0 zurücksetzen
		*m_shiftRegisterClock = 0;
	}

	// "value" ins Attribut "m_preparedOutput" bzw. Schiebregister speichern
	m_preparedOutput = value;
}

void CShiftRegisterOutputExtender::updateOutput() {
	// Übernehmen Sie den Wert im Schieberegister durch Ansteuern
	// von m_bufferRegisterClock an die Ausgänge.
	// Aktualisieren Sie m_currentOutput;

	// SRCLK auf 0 setzen
	*m_bufferRegisterClock = 0;

	// Bei positiver Flanke werden ins Pufferregister übernommen und damit an
	// die Ausgänge weitergeleitet
	*m_bufferRegisterClock = 1;

	// SRBLK auf 0 zurücksetzen
	*m_bufferRegisterClock = 0;

	// Attribut "m_currentOutput" aktualisieren
	m_currentOutput = m_preparedOutput;
}

void CShiftRegisterOutputExtender::write(uint8_t value) {
	prepareOutput(value);
	updateOutput();
}

CShiftRegisterOutputExtender& CShiftRegisterOutputExtender::operator =(
		uint8_t value) {
	write(value);
	return *this;
}

uint8_t CShiftRegisterOutputExtender::read() const {
	return m_currentOutput;
}

CShiftRegisterOutputExtender::operator int() const {
	return read();
}
