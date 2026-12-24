/*
 * CMeasuringDevice.cpp
 *
 *
 */
#include "CMeasuringDevice.h"
CMeasuringDevice::CMeasuringDevice(CSevenSegmentDisplay *display, BusIn *keys,
		BusOut *leds, BufferedSerial *usart, AnalogIn *voltageInput) {
	m_display = display;
	m_keys = new CDebouncer(keys);
	m_leds = leds;
	m_usart = usart;
	m_voltageInput = voltageInput;
	m_previousKeyState = 0;
	m_newKeyState = 0;
	m_keyPushed = 0;
	m_stateofStart = false;
	m_stateofHold = false;

	// Entprellte Taster und Timer für Messung und PC-Ausgabe anlegen
	m_waitTime = new CPolledTimer(100);
	m_pcTimer = new CPolledTimer(100);

	// Am Anfang Messwert Null
	m_measuredValue = 0;
	m_display->setValue(0);

	// Am Anfang Hold-modus aus
	m_stateofHold = false;

	// Am Anfang fortlaufende Messungen aus
	m_stateofStart = false;

	// Am Anfang Anzeige-Modus Balken
	m_mode = 1;

	// Beim Einschalten Taster 'v' vom PC
	m_pcButton = 'v';
	m_usart->write("MIT-Digitalvoltmeter : SW-Rev. 0.1\r\n", 36);
}

void CMeasuringDevice::pollKeys() {
	m_newKeyState = m_keys->read();
	m_keyPushed = m_newKeyState & ~m_previousKeyState;

	// wird Taster 3 gedrückt
	if (m_keyPushed & 0x08) {
		// Methode singleMeasure() aufrufen
		singleMeasure();
		// Ansonsten
	} else {
		// Methode continuousMeasure() aufrufen
		continuousMeasure();
	}

	// Wird eines der Taster 4 bis 7 gedrückt
	if (m_keyPushed & 0xf0) {
		// wird die Anzeige-Modus gewechselt
		changeDisplayMode();

		// Ansonsten
	} else {
		// Methode setDisplayMode() aufrufen
		setDisplayMode();
	}
	m_previousKeyState = m_newKeyState;
}

CMeasuringDevice::~CMeasuringDevice() {
	delete m_keys;
	delete m_waitTime;
	delete m_pcTimer;
}

void CMeasuringDevice::poll() {
	pollKeys();
	pollUsart();
}

void CMeasuringDevice::singleMeasure() {
	// Aktueller Wert des ADC auslesen
	m_measuredValue = m_voltageInput->read_voltage();

	// Display auf 7-Segment-Anzeige
	m_display->setValue(m_measuredValue);

	// aktive fortlaufende Messung beenden
	m_stateofStart = false;
	m_stateofHold = false;

	// Info der Aktivität am PC ausgeben
	m_usart->write("Einzelmessung gestartet\r\n", 26);
}

void CMeasuringDevice::continuousMeasure() {
	// Wird die Taster 2 (Start) gedrückt
	if (m_keyPushed == 0x04) {
		startContinuousMeasure();
	}

	// Wird die Taster 1 (Hold) gedrückt
	if (m_keyPushed == 0x02) {
		toggleHold();
	}

	// Wird die Taster 0 (Stop) gedrückt
	if (m_keyPushed == 0x01) {
		stopMeasure();
	}

	// Wenn "Hold" während der fortlaufenden Messungen aktiv
	if ((m_stateofStart == true) && (m_stateofHold == true)) {
		// "Hold-ON" modus einschalten
		m_display->setValue(m_measuredValue);
	}
	if (m_waitTime->timeReached()) {
		// Wenn fortlaufenden Messungen aktiv und "Hold" inaktiv
		if ((m_stateofStart == true) && (m_stateofHold == false)) {
			// aktueller Wert des ADCs alle 100ms neu auslesen und dann auf
			// 7-Segment-Anzeige anzeigen
			m_measuredValue = m_voltageInput->read_voltage();
			m_display->setValue(m_measuredValue);
		}
	}
}

void CMeasuringDevice::startContinuousMeasure() {
	// Fortlaufende Messung starten
	m_stateofStart = true;
	m_stateofHold = false;

	// entsprechende Information am PC ausgeben
	m_usart->write("Dauermessung gestartet\r\n", 24);
}

void CMeasuringDevice::toggleHold() {
	// der Zustand von "Hold"-Modus ändert sich
	m_stateofHold = !m_stateofHold;

	// wenn "Hold" aktiv ist
	if ((m_stateofStart == true) && (m_stateofHold == true)) {
		// entsprechende Information am PC ausgeben
		m_usart->write("Dauermessung pausiert\r\n", 23);
	}

	// wenn "Hold" inaktiv ist
	if ((m_stateofStart == true) && (m_stateofHold == false)) {
		// entsprechende Information am PC ausgeben
		m_usart->write("Dauermessung fortgesetzt\r\n", 26);
	}
}

void CMeasuringDevice::stopMeasure() {
	// Die Messung beendet
	m_stateofStart = false;
	m_stateofHold = false;

	// Messwert aktualisieren und darstellen
	m_measuredValue = 0;
	m_display->setValue(m_measuredValue);

	// entsprechende Information am PC ausgeben
	m_usart->write("Dauermessung gestoppt\r\n", 23);
}

void CMeasuringDevice::changeDisplayMode() {
	// Wird der Taster 4 gedrückt
	if (m_keyPushed & 0x10) {
		// Anzeige-Modus PC wird aktiviert
		m_usart->write("Displaymodus: PC\r\n", 18);
		m_mode = 4;
	}

	// Wird der Taster 5 gedrückt
	if (m_keyPushed & 0x20) {
		// Anzeige-Modus Binär wird aktiviert
		m_usart->write("Displaymodus: Binär\r\n", 22);
		m_mode = 2;
	}

	// Wird der Taster 6 gedrückt
	if (m_keyPushed & 0x40) {
		// Anzeige-Modus BCD wird aktiviert
		m_usart->write("Displaymodus: BCD\r\n", 19);
		m_mode = 3;
	}

	// Wird der Taster 7 gedrückt
	if (m_keyPushed & 0x80) {
		// Anzeige-Modus Balken wird aktiviert
		m_usart->write("Displaymodus: Balken\r\n", 22);
		m_mode = 1;
	}

	// die Methode setDisplayMode() aufrufen
	setDisplayMode();
}

void CMeasuringDevice::setDisplayMode() {
	switch (m_mode) {
	// Wenn Anzeige-Modus Balken aktiv
	case 1:
		// Methode balkenDisplay() aufrufen
		balkenDisplay();
		break;

		// Wenn Anzeige-Modus Binär aktiv
	case 2:
		// Methode binaryDisplay() aufrufen
		binaryDisplay();
		break;

		// Wenn Anzeige-Modus BCD aktiv
	case 3:
		// Methode bcdDisplay() aufrufen
		bcdDisplay();
		break;

		// Wenn Anzeige-Modus PC aktiv
	case 4:
		// Methode pcDisplay() aktiv
		pcDisplay();
		break;
	}
}

void CMeasuringDevice::binaryDisplay() {
	// Messwert auf den Bereich 0 bis 255 abbilden und als Binarzahl auf den
	// LEDs ausgeben
	m_leds->write(static_cast<int>(m_measuredValue * 255 / 3.3));
}

void CMeasuringDevice::bcdDisplay() {
	// Messwert in Zehntelvolt umrechnen
	uint8_t measuredValue = static_cast<int>(m_measuredValue * 10);

	// Vorkommastelle in Bits 4-7, erste Nachkommastelle in Bits 0-3
	int integerPart = measuredValue / 10;
	int decimalPart = measuredValue % 10;
	m_leds->write((integerPart << 4) | decimalPart);
}

void CMeasuringDevice::balkenDisplay() {
	// Anzahl der leuchtenden LEDs aus dem Messwert berechnen
	int ledCount = static_cast<int>(m_measuredValue * 9 / 3.3);

	// Leuchtenden LEDs auf höchsten 8 begrenzen
	if (ledCount > 8) {
		ledCount = 8;
	}

	// Die linken ledCount LEDs einschalten (LED 7 ist ganz links)
	m_leds->write((0xff00 >> ledCount) & 0xff);
}

void CMeasuringDevice::pcDisplay() {
	// Alle LEDs im PC-Modus ausschalten
	m_leds->write(0);

	// Messwert in festen Zeitabständen senden
	if (m_pcTimer->timeReached()) {
		char data[8];

		// Messwert in Millivolt umrechnen
		int millivolt = static_cast<int>(m_measuredValue * 1000 + 0.5);

		// Der Wert steht immer linksbündig in derselben Zeile
		data[0] = '\r';
		data[1] = '0' + millivolt / 1000;
		data[2] = ',';

		// drei Nachkommastellen
		data[3] = '0' + (millivolt / 100) % 10;
		data[4] = '0' + (millivolt / 10) % 10;
		data[5] = '0' + (millivolt % 10);

		// Einheit senden
		data[6] = '_';
		data[7] = 'V';
		m_usart->write(data, 8);
	}
}

void CMeasuringDevice::pollUsart() {
	// Wenn ein Zeichen uber die serielle Schnittstelle epfangen wurde
	if (m_usart->readable() == true) {
		// dieses Zeiche wird in m_pcButton speichert
		m_usart->read(&m_pcButton, 1);

		// Wenn es e oder f oder h oder s ist
		if (m_pcButton == 'e' || m_pcButton == 'f' || m_pcButton == 'h'
				|| m_pcButton == 's') {
			// Methode serialPortOperationMeasure() wird aufgerufen
			serialPortOperationMeasure(m_pcButton);
		}

		// Wenn es b oder c oder i oder p ist
		else if (m_pcButton == 'b' || m_pcButton == 'c' || m_pcButton == 'i'
				|| m_pcButton == 'p') {
			// Methode serialPortOperationDisplay() wird aufgerufen
			serialPortOperationDisplay(m_pcButton);
		}

		// Wenn es 'v' ist
		else if (m_pcButton == 'v') {
			// Der entsprechende Text auf COM wird ausgegeben
			m_usart->write("MIT-Digitalvoltmeter : SW-Rev. 0.1\r\n", 36);
		}

		// Wenn das Zeichen ungültig ist
		else {
			// Fehlermeldung ausgeben
			m_usart->write("Unbekannter Befehl\r\n", 20);
		}
	}
}

void CMeasuringDevice::serialPortOperationMeasure(char data) {
	switch (data) {
	// PC-Taster 'e': Einzelmessung
	case 'e':
		singleMeasure();
		break;

		// PC-Taster 'f': Dauermessung
	case 'f':
		// Der Taster 2 wird entsprechend gedrückt
		m_keyPushed = 0x04;

		// Methode continuousMeasure() aufrufen
		continuousMeasure();
		break;

		// PC-Taster 'h': Dauermessung pausiert/fortgesetzt
	case 'h':
		// Der Taster 1 wird entsprechend gedrückt
		m_keyPushed = 0x02;

		// Methode continuousMeasure() aufrufen
		continuousMeasure();
		break;

		// PC-Taster 's': Dauermessung gestoppt
	case 's':
		// Der Taster 0 wird entsprechend gedrückt
		m_keyPushed = 0x01;

		// Methode continuousMeasure() aufrufen
		continuousMeasure();
		break;
	}
}

void CMeasuringDevice::serialPortOperationDisplay(char data) {
	switch (data) {
	// PC-Taster b: Taster 7
	case 'b':
		m_keyPushed = 0x80;
		break;

		// PC-Taster c: Taster 6
	case 'c':
		m_keyPushed = 0x40;
		break;

		// PC-Taster i: Taster 5
	case 'i':
		m_keyPushed = 0x20;
		break;

		// PC-Taster p: Taster 4
	case 'p':
		m_keyPushed = 0x10;
		break;
	}

	// Methode changeDisplayMode() aufrufen
	changeDisplayMode();
}

