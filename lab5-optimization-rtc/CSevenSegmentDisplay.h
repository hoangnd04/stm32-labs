/*
 * CSevenSegmentDisplay.h
 *
 *  Created on: 18.10.2020
 *      Author: mnl
 */

#ifndef CSEVENSEGMENTDISPLAY_H_
#define CSEVENSEGMENTDISPLAY_H_

#include "CShiftRegisterOutputExtender.h"
extern "C" void TIM1_UP_TIM10_IRQHandler();

/**
 * Modelliert eine 4-stellige 7-Segment-Anzeige. Um eine "aktive" und
 * flackerfreie Darstellung zu erhalten, muss sichergestellt werden,
 * dass die Methode "activateNextDigit" mindestens alle 5 ms aufgerufen wird.
 */
class CSevenSegmentDisplay {
private:
	static uint8_t patterns[];
	CShiftRegisterOutputExtender *m_ssdSegments;  // Segment a-g steuern
	DigitalOut *m_digits[4];    // die Position der leuchtenden LED steuern
	uint8_t m_activeDigit;     //  die aktive Pos speichern
	uint8_t m_values[4];   // den Wert in jedem Pos speichern
	int m_decimalPoint;
	static CSevenSegmentDisplay *m_instance;

	/**
		 * Hilfsmethode für das Zeitmultiplexverfahren. Aktiviert die nächste
		 * Anzeigestelle.
		 */
	void activateNextDigit();
    void initTimer();
    void turnoffSegment();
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

	/*
	 * Eine Variable digit wird vorher angegeben. Pruf erstmal ,ob die Anzeigestelle
	 * innerhalb 0 und 3 liegt. Wenn ja, leuchtet zusatzlich ein Dezimalpunkt
	 */
	void setDecimalPoint(int digit);

	/*  Methode, um den angegeben Wert zeigen
	 * Wenn der Wert <0 || > 9999, wird 'EEEE' gezeigt
	 */
	void setValue(int value);

	/*
	 *
	 */
	void setValue(float value);

	CSevenSegmentDisplay& operator=(int value);
	CSevenSegmentDisplay& operator=(float value);

	friend void TIM1_UP_TIM10_IRQHandler();

	void setBrightness (int percent);
	int getBrightness();
};

#endif /* CSEVENSEGMENTDISPLAY_H_ */
