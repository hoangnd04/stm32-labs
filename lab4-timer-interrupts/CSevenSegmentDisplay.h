/*
 * CSevenSegmentDisplay.h
 *
 *  Created on: 18.10.2020
 *      Author: mnl
 */

#ifndef CSEVENSEGMENTDISPLAY_H_
#define CSEVENSEGMENTDISPLAY_H_

#include "CShiftRegisterOutputExtender.h"

// C-Funktion muss vor der Klassendefinition deklariert
extern "C" void TIM1_UP_TIM10_IRQHandler();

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
	static CSevenSegmentDisplay *m_instance;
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

	/**
	 * Leuchtet zusaetzlich der Dezimalpunkt, wenn er im zulässigen Bereich
	 * liegt
	 *
	 * @param digit die Anzeigestelle des Dezimalpunktes
	 */
	void setDecimalPoint(int digit);

	/**
	 * Zeigt den angegebenen Wert an
	 *
	 * @param value der Wert
	 */
	void setValue(int value);

	/**
	 * Zeigt den angegebenen Wert mit korrektem Dezimalpunkt an
	 *
	 * @param value der Wert
	 */
	void setValue(float value);

	/**
	 * Stellt Funktion der Methode setValue als überladenen Zuweisungsoperator
	 * zur Verfügung.
	 *
	 * @param value der auszugebende Wert, dezimal
	 */
	CSevenSegmentDisplay& operator=(float value);

	/**
	 * Stellt Funktion der Methode setValue als überladenen Zuweisungsoperator
	 * zur Verfügung.
	 *
	 * @param value der auszugebende Wert, integral
	 */
	CSevenSegmentDisplay& operator=(int value);

	/**
	 * C-Funktion wird zum Freund gemacht
	 */
	friend void TIM1_UP_TIM10_IRQHandler();

	/**
	 * Die Helligkeit wird mit der setter-Methode eingestellt. Werte kleiner als
	 * 5 werden wie 5 behandelt, werte größer als 100 werden wie 100 behandelt.
	 *
	 * @param percent die Helligkeit der Anzeige in prozent
	 */
	void setBrightness(int percent);

	/**
	 * Liefert die eingestellte Helligkeit der Anzeige
	 */
	int getBrightness();
private:
	/**
	 * Hilfsmethode für das Zeitmultiplexverfahren. Aktiviert die nächste
	 * Anzeigestelle.
	 */
	void activateNextDigit();

	/**
	 * Konfiguriert Timer 10, dass er alle 5 ms einen Update-Interrupt
	 * auslöst, in dem die nächste Anzeigestelle aktiviert wird.
	 */
	void initTimer();

	/**
	 * Alle Stellen der Anzeige werden ausgeschaltet, wenn Compare-Interrupt
	 * aufgerufen wird.
	 */
	void turnoffSegments();
};

#endif /* CSEVENSEGMENTDISPLAY_H_ */
