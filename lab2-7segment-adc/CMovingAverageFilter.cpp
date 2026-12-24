/*
 * CMovingAverageFilter.cpp
 *
 *      Author: Dinh Hoang Nguyen
 */

#include "CMovingAverageFilter.h"

CMovingAverageFilter::CMovingAverageFilter(uint16_t size) {
	// Ungültige Größe 0 durch den Standardwert 16 ersetzen
	if (size == 0) {
		size = 16;
	}

	// Array anlegen und Startwerte der Attribute setzen
	m_valuesSize = size;
	m_values = new uint16_t[m_valuesSize];
	m_nextIndex = 0;
	m_sum = 0;

	// das Array mit 0-Werten initialisieren
	for (int i = 0; i < m_valuesSize; ++i) {
		m_values[i] = 0;
	}
}

CMovingAverageFilter& CMovingAverageFilter::operator <<(uint16_t value) {
	// Wenn das Ende des Arrays erreicht ist...
	if (m_nextIndex >= m_valuesSize) {
		// m_nextIndex wird auf 0 zurückgesetzt
		m_nextIndex = 0;
	}

	// den ältesten Wert von der Summe abziehen.
	m_sum -= m_values[m_nextIndex];

	// der neue Wert wird zur Summe addiert
	m_sum += value;

	// der neue Wert wird in den Filter hinein gegeben
	m_values[m_nextIndex] = value;

	// zum nächsten Index für den nächsten alten Wert übergehen
	m_nextIndex++;
	return *this;

}

CMovingAverageFilter::operator uint16_t() const {
	return m_sum / m_valuesSize;
}

CMovingAverageFilter::~CMovingAverageFilter() {
	delete[] m_values;
}
