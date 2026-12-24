/*
 * CExponentialFilter.h
 *
 *      Author: Dinh Hoang Nguyen
 */

#ifndef CEXPONENTIALFILTER_H_
#define CEXPONENTIALFILTER_H_

class CExponentialFilter {
private:
	// Gegenwartsfaktor, liegt im Bereich [0,1]
	float m_factor;

	// Schätzwert der Vorperiode
	float m_last;
public:
	/*
	 * Erzeugt einen neuen Filter mit dem angegebenen Gegenwartsfaktor.
	 * Der anfängliche Schätzwert ist 0
	 *
	 * @param Factor der Glättungsfaktor/Gegenwartsfaktor
	 */
	CExponentialFilter(float Factor);

	/*
	 * Übergibt einen neuen Messwert an den Filter und berechnet daraus
	 * einen neuen Schätzwert
	 *
	 * @param value der neue geglätete Wert
	 * @return eine Referenz auf diesen Filter
	 */
	CExponentialFilter& operator<<(float value);

	/*
	 * Liefert den aktuellen geglätteten Wert
	 *
	 * @return der aktuelle Schätzwert
	 */
	operator float() const;
};

#endif /* CEXPONENTIALFILTER_H_ */
