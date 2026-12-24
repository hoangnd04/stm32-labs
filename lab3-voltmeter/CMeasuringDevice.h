/*
 * CMeasurementDevice.h
 *
 *  Created on: Nov 4, 2020
 *      Author: mnl
 */

#ifndef CMEASURINGDEVICE_H_
#define CMEASURINGDEVICE_H_

#include "mbed.h"
#include "CSevenSegmentDisplay.h"
#include "CDebouncer.h"
#include "CPolledTimer.h"

/**
 * Repräsentiert die realisierte Anwendung "Messgerät".
 */
class CMeasuringDevice {
private:
	CSevenSegmentDisplay *m_display;
	CDebouncer *m_keys;
	BusOut *m_leds;
	BufferedSerial *m_usart;
	AnalogIn *m_voltageInput;

	// Taster-Zusand verwalten
	uint8_t m_previousKeyState;
	uint8_t m_newKeyState;
	uint8_t m_keyPushed;

	// Zustand der fortlaufenden Messung: true = aktiv, false= inaktiv
	bool m_stateofStart;

	// Zustand des HOLD-Modus
	bool m_stateofHold;

	// Wartezeit der forlaufenden Messung: 100ms
	CPolledTimer *m_waitTime;

	// Taktgeber für die Ausgabe des Messwerts an den PC
	CPolledTimer *m_pcTimer;

	// Der zuletzt gemessene Wert
	float m_measuredValue;

	// Zustand der Anzeige-Modus: 1 als Balken, 2 als Binär, 3 als BCD, 4 als PC
	unsigned short m_mode;

	// eingegebener Taster vom Terminal-PC
	char m_pcButton;

public:
	/**
	 * Erzeugt ein neues Exemplar der Anwendung, das die angegebenen
	 * Hardware-Komponenten benutzt.
	 *
	 * Die Taster werden über ein Exemplar von CDebouncer entprellt.
	 * Da die Klasse CDebouncer keinen Default-Konstruktor hat, kann
	 * das Objekt nicht als Attribut definiert werden, sondern muss im
	 * Konstruktor auf dem Heap erzeugt und im Destruktor wieder
	 * freigegeben werden.
	 *
	 * @param display die 7-Segment-Anzeige
	 * @param keys die Eingänge, an die die Taster angeschlossen sind
	 * @param leds die Ausgänge, an die die LEDs angeschlossen sind
	 * @param usart die serielle Schnittstelle
	 * @param voltageInput der Analogeingang
	 */
	CMeasuringDevice(CSevenSegmentDisplay *display, BusIn *keys, BusOut *leds,
			BufferedSerial *usart, AnalogIn *voltageInput);

	/**
	 * Gibt die allokierten Ressourcen wieder frei.
	 */
	~CMeasuringDevice();

	/**
	 * Ruft die privaten poll...-Methoden zur Verarbeitung der
	 * verschiedenen Eingabequellen auf.
	 */
	void poll();

	/**
	 * Prüft, welche Taster gedrückt wird. Wenn der Taster 3 gedrückt wird,
	 * läuft die Einzelmessung. Wird der Taster 2 gedrückt, läuft die
	 * fortlaufenden Messungen. Dann werden die Taster 0 und 1 verwendet, um
	 * während dieser fortlaufenden Messungen 'Stop' oder 'Hold' einzuschalten.
	 * Wenn eines der Taster von 4 bis 7 gedrückt wird, ändert sich der Zustand
	 * der Modus-Anzeige. Ansonsten wird die Methode setDisplayMode()
	 * aufgerufen
	 */
	void pollKeys();

	/**
	 * Die Einzelmessung wird durchgeführt. Das heißt: der zuletzt gemessener
	 * Wert wird übernommen und angezeigt, wenn die Taste "Start" gedrueckt
	 * wird
	 */
	void singleMeasure();

	/**
	 * Der Wert des ADC wird alle 100ms neu ausgelesen und angezeigt, wenn
	 * Taste Start gedrückt wird. Taste "Hold" pausiert das Programm und
	 * der zuletzt gemessene Wert permanent angezeigt. Erneutes Drücken der
	 * Taste "Hold" setzt die Messung fort. Taste "Stop" beendet die
	 * Messung
	 */
	void continuousMeasure();

	/**
	 * Startet die fortlaufende Messung und gibt eine Information am PC aus.
	 */
	void startContinuousMeasure();

	/**
	 * Schaltet den "Hold"-Modus um und gibt den neuen Zustand am PC aus,
	 * wenn eine fortlaufende Messung aktiv ist.
	 */
	void toggleHold();

	/**
	 * Beendet die fortlaufende Messung, setzt den Messwert auf 0 und gibt
	 * eine Information am PC aus.
	 */
	void stopMeasure();

	/**
	 * Verändert die Anzeige-Modus
	 */
	void changeDisplayMode();

	/**
	 * Zeigt der zuletzt gemessene Wert sofort entsprechend dem neuen Modus auf
	 * der 7-Segment-Anzeige an
	 */
	void setDisplayMode();

	/**
	 * Die LEDs stellen den Messwert als Binärzahl dar
	 */
	void binaryDisplay();

	/**
	 * Den Messwert als BCD-Ziffer darstellen. Die LEDs werden die Stellen vor
	 * dem Komma und die erste Stelle nach dem Komma darstellen
	 */
	void bcdDisplay();

	/**
	 * Die LEDs stellen den Messwert als Balkenanzeige dar
	 */
	void balkenDisplay();

	/**
	 * Der Messwert wird über die serielle Schnittstelle an den PC übertragen
	 */
	void pcDisplay();

	/**
	 * Prüfen, ob ein neues Zeichen über die serielle Schnittstelle empfanfe
	 * wurde. Wenn das Zeichen gültig ist, wird die Methode bzw. die Ausgabe
	 * entsprechend zu diesem Zeichen aufgerufen und angezeigt. Wenn nicht wird
	 * eine Fehlermeldung auf der seriellen Schittstellen ausgegeben
	 */
	void pollUsart();

	/**
	 * Bedienen die Mess-Modus über die serielle Schnittstelle
	 */
	void serialPortOperationDisplay(char data);

	/**
	 * Bedienen die Anzeige-Modus über die serielle Schnittstelle
	 */
	void serialPortOperationMeasure(char data);
};

#endif /* CMEASURINGDEVICE_H_ */
