/*
 * CShiftRegisterOutputExtender.cpp
 *
 *  Created on: 17.10.2020
 *      Author: mnl
 */

#include "CShiftRegisterOutputExtender.h"

CShiftRegisterOutputExtender::CShiftRegisterOutputExtender(
		DigitalOut *serialData, DigitalOut *shiftRegisterClock,
		DigitalOut *bufferRegisterClock, DigitalOut *measuredPin) {

	m_serialData = serialData;
	m_shiftRegisterClock = shiftRegisterClock;
	m_bufferRegisterClock = bufferRegisterClock;
	m_measuredPin = measuredPin;
	m_currentOutput = 0;
	m_preparedOutput = 0;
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
	// ToDo
	m_measuredPin->write(1);
	// Informationen fürden direkten Zugriff aufdie GPIO-Register holen.
	GPIO_TypeDef *clockPort;
	uint32_t clockMask;
	gpioPortInfo(*m_shiftRegisterClock, clockPort, clockMask);
	GPIO_TypeDef *dataPort;
	uint32_t dataMask;
	gpioPortInfo(*m_serialData, dataPort, dataMask);
	doShift (clockPort, clockMask, dataPort, dataMask, value);
	m_preparedOutput = value;
	m_measuredPin->write(0);

}
void CShiftRegisterOutputExtender::doShift(GPIO_TypeDef *clockPort, uint32_t clockMask, GPIO_TypeDef *dataPort,
		uint32_t dataMask, uint8_t value) {
// Schieben Sie den übergebenen Wert durch Ansteuern der BSRR-
// Register für den Ausgang, der das Taktsignal liefert und den
// Ausgang, der das Datensignal liefert in einer Schleife(!)
// in das Schieberegister.
// ToDo
	clockPort->BSRR = clockMask;
	for (int i = 7; i >= 0; --i) {
        // Ist value an der Stelle i Eins...
		if ((value >>i) &0x01) {
        	dataPort->BSRR = dataMask;
        }
		else {
			dataPort->BSRR = dataMask<<16;
		}
	}
	clockPort->BSRR =clockMask <<16;
}

void CShiftRegisterOutputExtender::updateOutput() {
	// Übernehmen Sie den Wert im Schieberegister durch Ansteuern
	// von m_bufferRegisterClock an die Ausgänge.
	// Aktualisieren Sie m_currentOutput;
	// ToDo

	*m_bufferRegisterClock = 0;
	// RCLk erzeugen, bei positiven Flanken werden Daten in das Pufferregister weitergeleitet
	*m_bufferRegisterClock = 1;
	*m_bufferRegisterClock = 0;
	//  Aktualisieren Sie m_currentOutput
	m_currentOutput = m_preparedOutput;
}

void CShiftRegisterOutputExtender::write(uint8_t value) {
	prepareOutput(value);
	updateOutput();
}

CShiftRegisterOutputExtender& CShiftRegisterOutputExtender::operator =(
		uint8_t value) {
	// ToDo
	write(value);
	return *this;
}

uint8_t CShiftRegisterOutputExtender::read() const {
	// ToDo
	return m_currentOutput;
}

CShiftRegisterOutputExtender::operator int() const {
	// ToDo
	return read();
}
