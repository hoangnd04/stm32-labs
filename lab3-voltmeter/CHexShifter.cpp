/*
 * CHexShifter.cpp
 *
 */

#include "CHexShifter.h"

void CHexShifter::pollUsart() {
	// wenn ein neues Zeichenüber die serielle Schnittstelle empfangen wurde...
	if (m_usart->readable() == 1) {
		// das Zeichen wird zur Verarbeitung im processChar weitergegeben
		char character;
		m_usart->read(&character, 1);
		processChar(character);
	}
}

void CHexShifter::processChar(char c) {
	char validCharacter[16] = { '0', '1', '2', '3', '4', '5', '6', '7', '8',
			'9', 'a', 'b', 'c', 'd', 'e', 'f' };

	// Prüft, ob das gegebene Zeichen zulässig ist
	for (uint8_t i = 0; i <= 15; ++i) {
		if (c == validCharacter[i]) {
			// processDigit mit dem Ergebnis wird aufgeruft
			processDigit(i);
		}
	}
}

void CHexShifter::processDigit(uint8_t value) {
	// Einfügen von links
	if (m_insertLeft == true) {
		// Schiebt alle Stellen auf der 7-Segment-Anzeige nach links
		m_display->operator[](0) = m_display->operator[](1);
		m_display->operator[](1) = m_display->operator[](2);
		m_display->operator[](2) = m_display->operator[](3);

		// Stellt den übergebenen Wert ganz recht dar
		m_display->operator[](3) = value;
	}

	// Einfügen von rechts
	else {
		// Schiebt alle Stellen auf der 7-Segment-Anzeige nach recht
		m_display->operator[](3) = m_display->operator[](2);
		m_display->operator[](2) = m_display->operator[](1);
		m_display->operator[](1) = m_display->operator[](0);

		// Stellt den übergebenen Wert ganz links dar
		m_display->operator[](0) = value;
	}

	// Ruft sendDisplayedDigits auf
	sendDisplayedDigits();
}

void CHexShifter::sendDisplayedDigits() const {
	// ein Array von zulässigen Zeichen definieren
	char validCharacters[16] = { '0', '1', '2', '3', '4', '5', '6', '7', '8',
			'9', 'a', 'b', 'c', 'd', 'e', 'f' };

	// ein Array definieren, deren Elemente aktuelle Zeichen auf der
	// 7-Segment-Anzeige und zusätzlich 2 Zeichen für "Carriage Return" und
	// "Line Feed" enthalten
	char data[6];
	for (int i = 0; i <= 3; i++) {
		for (int j = 0; j < 16; j++) {
			if (m_display->operator [](i) == j) {
				data[i] = validCharacters[j];
			}
		}
	}

	// Carriage-Return
	data[4] = '\r';

	// Line Feed
	data[5] = '\n';

	// aktuelle Zeichen auf der 7-Segment-Zeichen in Putty-File schreiben
	m_usart->write(data, 6);
}
void CHexShifter::pollKeys() {
	// neuen Eingabewert einlesen
	m_newKeyState = m_keys->read();
	uint8_t keyPushed = m_newKeyState & ~m_previousKeyState;

	// Wird der Taster ganz rechts gedrueckt
	if (keyPushed & 0x01) {
		m_insertLeft = !m_insertLeft;
	}

	// Einfügen von links
	if (m_insertLeft == true) {
		m_leds->write(1);
	} else {
		m_leds->write(0);
	}

	// diese neuen Eingabewerte in previousKeyStates speichern
	m_previousKeyState = m_newKeyState;
}

CHexShifter::CHexShifter(CSevenSegmentDisplay *display, BusIn *keys,
		BusOut *leds, BufferedSerial *usart) {
	m_display = display;

	//am Anfang "0000"
	m_display->setValue(0);

	//Attribut m_keys als ein Objekt auf dem Heap erzeugen
	m_keys = new CDebouncer(keys);
	m_leds = leds;

	//am Anfang alle Leds aus
	m_leds->write(0);
	m_usart = usart;
	m_previousKeyState = 0;
	m_newKeyState = 0;

	//am Anfang "Einfügen von recht"
	m_insertLeft = false;
}

CHexShifter::~CHexShifter() {
	//m_keys wieder freigeben
	delete m_keys;
}

void CHexShifter::poll() {
	pollUsart();
	pollKeys();
}
