/*
 * CMovingAverageFilter.h
 *
 *      Author: Dinh Hoang Nguyen
 */

#ifndef CMOVINGAVERAGEFILTER_H_
#define CMOVINGAVERAGEFILTER_H_
#include "mbed.h"
class CMovingAverageFilter {
private:
	// Array zum Speichern der Messwerte
	uint16_t *m_values;

	// Size des Arrays
	uint16_t m_valuesSize;

	// Attribut zeigt gleichzeitig auf den ältesten Wert und auf die Stelle, an
	// der ein neuer Wert gespeichert werden muss
	uint16_t m_nextIndex;

	// Summe aller akutell Messwerte
	uint32_t m_sum;
public:
	/**
	 * Erzeugt einen neuen Filter, der den gleitenden Mittelwert über N Werte
	 * bildet
	 *
	 * @param size Size des Arrays
	 */
	CMovingAverageFilter(uint16_t size);

	/**
	 * Neue Werte werden in den Filter hinein gegeben
	 *
	 * @param value der neue Wert
	 */
	CMovingAverageFilter& operator <<(uint16_t value);

	/**
	 * liefert den gefilterten Wert
	 *
	 */
	operator uint16_t() const;

	/**
	 * Gibt den Speicher für die gespeicherten Messwerte wieder frei
	 */
	~CMovingAverageFilter();
};

#endif /* CMOVINGAVERAGEFILTER_H_ */
