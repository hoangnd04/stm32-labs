/*
 * CSevenSegmentDisplay.h
 *
 *  Created on: 18.10.2020
 *      Author: mnl
 */

#ifndef CSEVENSEGMENTDISPLAY_H_
#define CSEVENSEGMENTDISPLAY_H_

#include "CShiftRegisterOutputExtender.h"

/**
 * Modelliert eine 4-stellige 7-Segment-Anzeige. Um eine "aktive" und
 * flackerfreie Darstellung zu erhalten, muss sichergestellt werden,
 * dass die Methode "activateNextDigit" mindestens alle 5 ms aufgerufen wird.
 */
class CSevenSegmentDisplay {
private:
	static uint8_t patterns[];
	CShiftRegisterOutputExtender *m_ssdSegments;
	DigitalOut *m_digits[4];
	uint8_t m_activeDigit;
	uint8_t m_values[4];
	int m_decimalPoint;

public:
	/**
	 * Erzeugt ein neues Objekt, das eine 4-stellige 7-Segment-Anzeige
	 * ansteuert, deren Segmente (und Dezimalpunkt) an das über
	 * ssdSegments ansteuerbare Schieberegister angeschlossen sind und
	 * deren Anzeigestellen über die übergebenen digitalen Ausgänge
	 * aktiviert werden können.
	 *
	 * @param ssdSegments die Modellierung des Schieberegisters zur
	 *  Ansteuerung der Segemente
	 * @param digits die Ausgänge zum Aktivieren der Anzeigestellen
	 */
	CSevenSegmentDisplay(CShiftRegisterOutputExtender *ssdSegments,
			DigitalOut *digits[4]);

	/**
	 * Hilfsmethode für das Zeitmultiplexverfahren. Aktiviert die nächste
	 * Anzeigestelle.
	 */
	void activateNextDigit();

	/**
	 * Ermöglicht den Zugriff auf die an der ausgewählten Anzeigestelle
	 * darzustellende Ziffer. Da eine Referenz auf den gespeicherten Wert
	 * zurückgeliefert wird, kann der Operator sowohl als Ziel einer
	 * Zuweisung als auch zum Abfragen des aktuell gespeicherten Wertes
	 * verwendet werden.
	 *
	 * @param position Index der Anzeigestelle (0 für Stelle ganz rechts)
	 * @return Referenz auf den an der ausgewählten Stelle anzuzeigenden Wert
	 */
	uint8_t& operator[](int position);

	/**
	 * Leuchtet zusaetzlich der Dezimalpunkt, wenn er im zulässigen Bereich
	 * liegt
	 *
	 * @param digit die Anzeigestelle des Dezimalpunktes
	 */
	void setDecimalPoint(int digit);

	/**
	 * Zeigt den angegebenen ganzzahligen Wert ohne Dezimalpunkt an. Liegt
	 * der Wert außerhalb von 0 bis 9999, wird "EEEE" angezeigt.
	 *
	 * @param value der Wert
	 */
	void setValue (int value);

	/**
	 * Zeigt den angegebenen Fließkommawert mit vier Ziffern und passend
	 * gesetztem Dezimalpunkt an. Liegt der Wert über 9999, wird "EEEE"
	 * angezeigt
	 *
	 * @param value der Wert
	 */
	void setValue (float value);

	/**
	 * Stellt Funktion der Methode setValue als überladenen Zuweisungsoperator
	 * zur Verfügung.
	 *
	 * @param value der auszugebende Wert, dezimal
	 */
	CSevenSegmentDisplay& operator=( float value);

	/**
	 * Stellt Funktion der Methode setValue als überladenen Zuweisungsoperator
	 * zur Verfügung.
	 *
	 * @param value der auszugebende Wert, integral
	 */
	CSevenSegmentDisplay& operator=( int value);
};

#endif /* CSEVENSEGMENTDISPLAY_H_ */
