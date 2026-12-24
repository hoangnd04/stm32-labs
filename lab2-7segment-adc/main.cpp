#include "mbed.h"

#include "breadboard.h"
#include "CShiftRegisterOutputExtender.h"
#include "CSevenSegmentDisplay.h"
#include "CDebouncer.h"
#include "CPolledTimer.h"
#include "CMovingAverageFilter.h"
#include "CExponentialFilter.h"

BusOut leds(BB_LED_0, BB_LED_1, BB_LED_2, BB_LED_3, BB_LED_4, BB_LED_5,
BB_LED_6, BB_LED_7);
BusIn keys(BB_BTN_0, BB_BTN_1, BB_BTN_2, BB_BTN_3, BB_BTN_4, BB_BTN_5,
BB_BTN_6, BB_BTN_7);

// DigitalOut led1(LED1);

DigitalOut ssdSerialData(SSD_SER);
DigitalOut ssdShiftRegisterClock(SSD_SCLK);
DigitalOut ssdBufferRegisterClock(SSD_RCLK);

DigitalOut ssdDigit0(SSD_DIGIT_0, OpenDrainNoPull);
DigitalOut ssdDigit1(SSD_DIGIT_1, OpenDrainNoPull);
DigitalOut ssdDigit2(SSD_DIGIT_2, OpenDrainNoPull);
DigitalOut ssdDigit3(SSD_DIGIT_3, OpenDrainNoPull);

/**
 * Implementierung der Lösung zur Aufgabe 1.
 */
void task1() {
	// Objekt von Typ CShiftRegisterOutputExtender erzeugen
	CShiftRegisterOutputExtender ssdSegments(&ssdSerialData,
			&ssdShiftRegisterClock, &ssdBufferRegisterClock);

	// Objekt von Typ CDebouncer erzeugen
	CDebouncer advKey(&keys);

	// Die rechte Anzeigestelle aktivieren
	ssdDigit0 = 1;
	ssdDigit1 = 0;
	ssdDigit2 = 0;
	ssdDigit3 = 0;
	while (true) {
		// Zuweisen ssdSegments auf das Bit-Muster von den Tastern
		ssdSegments = ~advKey.read();
	}
}

/**
 * Liest die Taster ein, ermittelt den 4-bit Index und zeigt die entsprechende
 * Hexadezimalziffer auf der 7-Segment-Anzeige an.
 */
void task2() {
	// Array mit den Segment-Mustern für die Ziffern 0-9 und die
	// Buchstaben A-F initialisieren
	uint8_t patterns[16] = { 0b11010111, 0b00010001, 0b10001111, 0b10011011,
			0b01011001, 0b11011010, 0b11011110, 0b10010001, 0b11011111,
			0b11011011, 0b11011101, 0b01011110, 0b11000110, 0b00011111,
			0b11001110, 0b11001100 };

	// Objekt von Typ CShiftRegisterOutputExtender erzeugen
	CShiftRegisterOutputExtender ssdSegments(&ssdSerialData,
			&ssdShiftRegisterClock, &ssdBufferRegisterClock);

	// Objekt von Typ CDebouncer erzeugen
	CDebouncer advKey(&keys);

	// Die rechte Anzeigestelle aktivieren
	ssdDigit0 = 1;
	ssdDigit1 = 0;
	ssdDigit2 = 0;
	ssdDigit3 = 0;
	while (true) {
		// Bit-Muster der Taster einlesen
		uint8_t bitMuster = advKey.read();

		// ssdSegments auf ein Element von pattern zuweisen, dessen Index den
		// Wert der vier niederwertigen Bit-Muster von den Tastern gleich ist
		uint8_t index = bitMuster & 0x0f;
		ssdSegments = ~patterns[index];
	}
}

/**
 * Zeigt die letzten vier Ziffern der Matrikelnummer an
 */
void task3() {
	// Objekt von Typ CShiftRegisterOutputExtender erzeugen
	CShiftRegisterOutputExtender ssdSegments(&ssdSerialData,
			&ssdShiftRegisterClock, &ssdBufferRegisterClock);
	DigitalOut *digits[] = { &ssdDigit0, &ssdDigit1, &ssdDigit2, &ssdDigit3 };

	// ein Objekt ssd vom Typ CSevenSegmentDisplay
	CSevenSegmentDisplay ssd(&ssdSegments, digits);

	// Matrikelnummer: 1137903
	ssd.operator[](0) = 7;
	ssd.operator[](1) = 9;
	ssd.operator[](2) = 0;
	ssd.operator[](3) = 3;

	// Dezimalpunkt setzen und alle 5ms die naechste Stelle aktivieren
	CPolledTimer digitTimer(5);
	ssd.setDecimalPoint(2);
	while (true) {
		if (digitTimer.timeReached()) {
			ssd.activateNextDigit();
		}
	}
}

/**
 * Zeigt jede Sekunde einen um den Faktor 10 größeren Fließkommawert an
 */
void task4() {
	// Objekt von Typ CShiftRegisterOutputExtender erzeugen
	CShiftRegisterOutputExtender ssdSegments(&ssdSerialData,
			&ssdShiftRegisterClock, &ssdBufferRegisterClock);
	DigitalOut *digits[] = { &ssdDigit0, &ssdDigit1, &ssdDigit2, &ssdDigit3 };

	// ein Objekt ssd vom Typ CSevenSegmentDisplay
	CSevenSegmentDisplay ssd(&ssdSegments, digits);
	CPolledTimer digitTimer(5);
	CPolledTimer showNext(1000);

	// Startwert setzen und anzeigen
	float value = 0.0001234;
	ssd.setValue(value);
	while (true) {
		// jede Sekunde den nächsten Wert anzeigen
		if (showNext.timeReached()) {
			ssd.setValue(value);

			// Bei jeder Iteration wird der Wert mit 10 multipliziert
			value = value * 10;
			if (value > 12340) {
				// wird 12340 angezeigt, der Wert auf 0.0001234 gesetzt
				value = 0.0001234;
			}
		}
		if (digitTimer.timeReached()) {
			ssd.activateNextDigit();
		}
	}
}

/**
 * Zeigt die am Potentiometer gemessene Spannung auf der 7-Segment-Anzeige
 * an. Die LED ganz rechts leuchtet, solange der Messwert außerhalb des
 * vom Analog Watchdog überwachten Bereichs liegt.
 */
void task5() {
	// Objekt von Typ CShiftRegisterOutputExtender erzeugen
	CShiftRegisterOutputExtender ssdSegments(&ssdSerialData,
			&ssdShiftRegisterClock, &ssdBufferRegisterClock);
	DigitalOut *digits[] = { &ssdDigit0, &ssdDigit1, &ssdDigit2, &ssdDigit3 };

	// ein Objekt ssd vom Typ CSevenSegmentDisplay
	CSevenSegmentDisplay ssd(&ssdSegments, digits);
	CPolledTimer digitTimer(5);

	// Ein Objekt poti vom Typ AnalogIn mit Referenzspannung von 3.3V
	AnalogIn poti(BB_POTI, 3.3f);

	// Ein Objekt measurementTimer vom Typ CPolledTimer mit taktperiode 20ms
	CPolledTimer measurementTimer(20);

	// Obere Grenze des Bereichs
	ADC1->HTR = 0xbff;

	// Untere Grenze des Bereichs
	ADC1->LTR = 0x3ff;

	// Überwachung einschalten
	ADC1->CR1 |= ADC_CR1_AWDEN;

	// Angezeigter Wert
	float value;
	while (true) {
		if (measurementTimer.timeReached()) {
			// die Spannung vom Typ float einlesen
			value = poti.read_voltage();
			ssd.setValue(value);

			// Prüft, ob das Wandlerergebnis außerhalb des Bereichs liegt
			if ((ADC1->SR & ADC_SR_AWD) != 0) {
				// wenn ja, schaltet es die rechte LED an
				leds = 0x01;

				// AWD-Bit wieder auf 0 setzen ohne die anderen Bits des SR zu
				// veraendern
				ADC1->SR &= ~ADC_SR_AWD;
			} else {
				// sonst schaltet es die rechte LED aus
				leds = 0x00;
			}
		}

		// alle 5 ms die naechste Anzeigestelle aktivieren
		if (digitTimer.timeReached()) {
			ssd.activateNextDigit();
		}
	}
}

/**
 * Arbeitet wie task5(), zeigt aber den gleitenden Mittelwert der letzten
 * 80 Messwerte an.
 */
void task6() {
	// Objekt von Typ CShiftRegisterOutputExtender erzeugen
	CShiftRegisterOutputExtender ssdSegments(&ssdSerialData,
			&ssdShiftRegisterClock, &ssdBufferRegisterClock);
	DigitalOut *digits[] = { &ssdDigit0, &ssdDigit1, &ssdDigit2, &ssdDigit3 };

	// ein Objekt ssd vom Typ CSevenSegmentDisplay
	CSevenSegmentDisplay ssd(&ssdSegments, digits);
	CPolledTimer digitTimer(5);

	// Ein Objekt poti vom Typ AnalogIn mit Referenzspannung von 3.3V
	AnalogIn poti(BB_POTI, 3.3f);

	// Ein Objekt measurementTimer vom Typ CPolledTimer mit taktperiode 20ms
	CPolledTimer measurementTimer(20);

	// Obere Grenze des Bereichs
	ADC1->HTR = 0xbff;

	// Untere Grenze des Bereichs
	ADC1->LTR = 0x3ff;

	// Überwachung einschalten
	ADC1->CR1 |= ADC_CR1_AWDEN;

	// ein gleitender Mittelwertfilter
	CMovingAverageFilter filter(80);

	// angezeigter Wert
	uint16_t value;
	while (true) {
		if (measurementTimer.timeReached()) {
			value = poti.read_u16();

			// neuen Wert in den Filter hinein gegeben
			filter = filter << value;

			// Umrechnen den Wert im float und anzeigen
			ssd.setValue((float) (filter * 3.3 / 65535)); // 65535 =0xffff

			// Prüft, ob das Wandlerergebnis außerhalb des Bereichs liegt
			if ((ADC1->SR & ADC_SR_AWD) != 0) {
				// wenn ja, schaltet es die rechte LED an
				leds = 0x01;

				// AWD-Bit wieder auf 0 setzen ohne die anderen Bits des SR zu
				// veraendern
				ADC1->SR &= ~ADC_SR_AWD;
			} else {
				// sonst schaltet es die rechte LED aus
				leds = 0x00;
			}
		}
		if (digitTimer.timeReached()) {
			ssd.activateNextDigit();
		}
	}
}

/**
 * Arbeitet wie task5(), glättet die Messwerte aber exponentiell mit dem
 * Glättungsfaktor 0,05, bevor sie angezeigt werden
 */
void task7() {
	// Objekt von Typ CShiftRegisterOutputExtender erzeugen
	CShiftRegisterOutputExtender ssdSegments(&ssdSerialData,
			&ssdShiftRegisterClock, &ssdBufferRegisterClock);
	DigitalOut *digits[] = { &ssdDigit0, &ssdDigit1, &ssdDigit2, &ssdDigit3 };

	// ein Objekt ssd vom Typ CSevenSegmentDisplay
	CSevenSegmentDisplay ssd(&ssdSegments, digits);
	CPolledTimer digitTimer(5);

	// Ein Objekt poti vom Typ AnalogIn mit Referenzspannung von 3.3V
	AnalogIn poti(BB_POTI, 3.3f);

	// Ein Objekt measurementTimer vom Typ CPolledTimer mit taktperiode 20ms
	CPolledTimer measurementTimer(20);

	// Obere Grenze des Bereichs
	ADC1->HTR = 0xbff;

	// Untere Grenze des Bereichs
	ADC1->LTR = 0x3ff;

	// Überwachung einschalten
	ADC1->CR1 |= ADC_CR1_AWDEN;

	// Ein Filter mit Glättungsfaktor
	CExponentialFilter filter(0.05);

	// eingelesene Spannung
	float value;
	while (true) {
		if (measurementTimer.timeReached()) {
			value = poti.read_voltage();

			// neuen Wert wird in den Filter hinein gegeben
			filter = filter << value;
			ssd.setValue((float) filter);

			// Prüft, ob das Wandlerergebnis außerhalb des Bereichs liegt
			if ((ADC1->SR & ADC_SR_AWD) != 0) {
				// wenn ja, schaltet es die rechte LED an
				leds = 0x01;

				// AWD-Bit wieder auf 0 setzen ohne die anderen Bits des SR zu
				// veraendern
				ADC1->SR &= ~ADC_SR_AWD;
			} else {
				// sonst schaltet es die rechte LED aus
				leds = 0x00;
			}
		}
		if (digitTimer.timeReached()) {
			ssd.activateNextDigit();
		}
	}
}

// Legen Sie weitere Funktionen taskN() (mit N = 3, 4, 5, ...) nach Bedarf an.

/**
 * Haupt- oder Einstiegsfunktion des Programms. Wird beim Start nach der
 * Initialisierung der globalen Variablen (bei Objekten: Aufruf des
 * Konstruktors) ausgeführt.
 */
int main() {
	// Falls notwendig, ergänzen Sie hier Aufrufe, um Konfigurationen
	// an globalen Objekten vorzunehmen, die nicht durch die Angabe von
	// Argumenten beim Aufruf des Konstruktors vorgenommen werden können.
	keys.mode(PullDown);

	// Aufruf der Funktion, die die Lösung der gerade bearbeiteten Aufgabe
	// implementiert.
	//task1();
	//task2();
	//task3();
	//task4();
	//task5();
	//task6();
	task7();

	/*
	 * Normalerweise endet der Aufruf einer der Funktionen task1(), task2()
	 * etc. nie, d.h. der nachfolgende Code wird nie ausgeführt. Für den
	 * Fall, dass Ihnen bei der Implementierung einer der Funktionen ein
	 * Fehler unterläuft, ist hier "sicherheitshalber" noch mal eine
	 * Endlossschleife.
	 */
	while (true) {
	}
}

