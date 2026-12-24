#include "mbed.h"
#include "breadboard.h"
#include "CShiftRegisterOutputExtender.h"
#include "CSevenSegmentDisplay.h"
// Legen Sie die globalen Objekte, die die Peripheriekomponenten
// repräsentieren, hier an (vor den Funktionen).

// DigitalOut led1(LED1);

BusIn keys(BB_BTN_0, BB_BTN_1, BB_BTN_2, BB_BTN_3,
		BB_BTN_4, BB_BTN_5, BB_BTN_6, BB_BTN_7);

AnalogIn poti(BB_POTI, 3.3);
DigitalOut ssdSerialData(SSD_SER);
DigitalOut ssdShiftRegisterClock(SSD_SCLK);
DigitalOut ssdBufferRegisterClock(SSD_RCLK);

DigitalOut ssdDigit0(SSD_DIGIT_0, OpenDrainNoPull);
DigitalOut ssdDigit1(SSD_DIGIT_1, OpenDrainNoPull);
DigitalOut ssdDigit2(SSD_DIGIT_2, OpenDrainNoPull);
DigitalOut ssdDigit3(SSD_DIGIT_3, OpenDrainNoPull);
DigitalOut measuredPin (PC_8);


void task1() {
	CShiftRegisterOutputExtender ssdSegments(&ssdSerialData,
				&ssdShiftRegisterClock, &ssdBufferRegisterClock, &measuredPin);
		DigitalOut *digits[] = { &ssdDigit3, &ssdDigit2, &ssdDigit1, &ssdDigit0 };
		//ein Objekt vom Typ CSevenSegmentDisplay erzeugt
		CSevenSegmentDisplay ssd(&ssdSegments, digits);
		//Zeigt die letzten vier Stellen meiner Matrikelnummer (1113973) an
		ssd = 3973;
		//Stellt einen Helligkeitswert von 33% ein
		ssd.setBrightness(33);
		DigitalOut led0(BB_LED_0);
		while (true) {
			// Ausführung von Interrupt Handlern verhindern und LED ausschalten.
			__disable_irq();
			led0 = 0;
			// Auf einen Interrupt warten. Wenn er auftritt wird die CPU wieder
			// aktiviert, der Interrupt Handler wird aber noch nicht ausgeführt.
			// Der Interrupt "steht aus" ("is pending").
			__WFI();
			// LED einschalten und die Ausführung von Interrupt Handlern wieder
			// zulassen. Der Handler wird damit sofort nach __enable_irq()
			// aufgerufen.
			led0 = 1;
			__enable_irq();
		}
}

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
	task1();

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

