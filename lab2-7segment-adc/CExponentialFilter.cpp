/*
 * CExponentialFilter.cpp
 *
 *      Author: Dinh Hoang Nguyen
 */

#include "CExponentialFilter.h"

CExponentialFilter::CExponentialFilter(float factor) {
	// Ungültigen Faktor außerhalb von [0, 1] durch 0,5 ersetzen
	if (factor < 0 || factor > 1) {
		factor = 0.5;
	}
	m_factor = factor;
	m_last = 0;
}
CExponentialFilter& CExponentialFilter::operator<<(float value) {
	// Neuen Schätzwert aus dem alten Schätzwert und dem Messwert berechnen
	m_last = m_last + m_factor * (value - m_last);
	return *this;
}

CExponentialFilter::operator float() const {
	return m_last;
}
