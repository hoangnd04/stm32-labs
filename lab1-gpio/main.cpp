#include "mbed.h"

#include "breadboard.h"
#include "CPolledTimer.h"
#include "CDebouncer.h"

// Legen Sie die globalen Objekte, die die Peripheriekomponenten
// repräsentieren, hier an (vor den Funktionen).

// DigitalOut led1(LED1);

BusOut leds(BB_LED_0, BB_LED_1, BB_LED_2, BB_LED_3, BB_LED_4, BB_LED_5,
BB_LED_6, BB_LED_7);
BusIn keys(BB_BTN_0, BB_BTN_1, BB_BTN_2, BB_BTN_3, BB_BTN_4, BB_BTN_5,
BB_BTN_6, BB_BTN_7);

/**
 * Die LEDs werden alle 100 ms ein- und wieder ausgeschaltet.
 */
void task1() {
	while (true) {
		// LEDs ausschalten
		leds = 0x00;
		thread_sleep_for(100);

		// LEDs einschalten
		leds = 0xff;
		thread_sleep_for(100);
	}
}

/**
 * Eine LED leuchtet, solange man den entsprechenden Taster drückt.
 */
void task2() {
	while (true) {
		// Eingabewerte von den Tastern einlesen und LEDs entsprechend leuchten
		leds = keys;
	}
}

/**
 * Schaltet bei jedem Drücken eines Tasters die darüberliegende LED um.
 */
void task3() {
	keys.mode(PullDown);
	int8_t previousKeyStates = keys.read();
	while (true) {
		// neue Eingabewerte einlesen
		int8_t newKeyStates = keys.read();

		// LED toggeln
		int8_t keyPushed = ~previousKeyStates & newKeyStates;
		leds = leds ^ keyPushed;

		// diese neuen Eingabewerte in previousKeyStates speichern
		previousKeyStates = newKeyStates;
	}
}

/**
 * Arbeitet wie task3(), liest die Taster aber entprellt über ein Objekt der
 * Klasse CDebouncer ein.
 */
void task4() {
	CDebouncer advKey(&keys, 500);
	keys.mode(PullDown);
	int8_t previousKeyStates = advKey.read();
	while (true) {
		// neue Eingabewerte einlesen
		int8_t newKeyStates = advKey.read();
		int8_t keyPushed = ~previousKeyStates & newKeyStates;

		// LED toggeln
		leds = leds ^ keyPushed;

		// diese neuen Eingabewerte in previousKeyStates speichern
		previousKeyStates = newKeyStates;
	}
}

/**
 * Realisiert ein Lauflicht, bei dem nacheinander jede der acht LEDs für
 * eine Sekunde leuchtet.
 */
void task5() {
	leds = 0x01;
	while (true) {
		// LED0 leuchtet für 1 Sekunde
		thread_sleep_for(1000);

		// LED1 bis LED7 leuchten nachfolgend auch für 1 Sekunde
		leds = leds << 1;
		if (leds == 0x80) {
			thread_sleep_for(1000);
			leds = 0x01;
		}
	}
}

/**
 * Liefert die seit dem Programmstart vergangene Zeit in Millisekunden.
 */
int64_t getCurrTime() {
	return std::chrono::duration_cast<std::chrono::milliseconds>(
			HighResClock::now().time_since_epoch()).count();
}

/**
 * Realisiert das Lauflicht aus task5() mit Hilfe einer Zielzeit statt mit
 * thread_sleep_for(). Zusätzlich kann jede LED über ihren Taster
 * umgeschaltet werden.
 */
void task6() {
	CDebouncer advKey(&keys, 500);

	// Wartezeit und Zielzeit definieren
	int64_t waitTime = 1000;
	int64_t targetTime = getCurrTime() + waitTime;
	keys.mode(PullDown);
	int8_t previousKeyStates = advKey.read();
	while (true) {
		// Wenn Taster gedrueckt wird...
		int8_t newKeyStates = advKey.read();
		int8_t keyPushed = ~previousKeyStates & newKeyStates;

		// LED umschalten
		leds = leds ^ keyPushed;
		previousKeyStates = newKeyStates;

		// Prüfen, ob die Zielzeit erreicht ist
		if (getCurrTime() > targetTime) {
			// Lauflicht weiterschieben, nach LED 7 wieder bei LED 0 beginnen
			leds = leds << 1;
			if (leds == 0x80) {
				thread_sleep_for(500);
				leds = 0x01;
			}

			// wenn alle LEDs aus...
			if (leds == 0) {
				// 4 erste LEDs an
				leds = 0x0f;
			}
			targetTime += waitTime;
		}
	}
}

/**
 * Schaltet LED 0 alle 500 ms, LED 1 alle 333 ms und LED 2 alle 250 ms um.
 */
void task7() {
	// Taktgeber für die drei LEDs
	CPolledTimer twoHz(500);
	CPolledTimer threeHz(333);
	CPolledTimer fourHz(250);
	while (true) {
		// LED0 alle 500ms umschalten
		if (twoHz.timeReached()) {
			leds = leds ^ (1 << 0);
		}

		// LED1 alle 333 ms umschalten
		if (threeHz.timeReached()) {
			leds = leds ^ (1 << 1);
		}

		// LED2 alle 250 ms umschalten
		if (fourHz.timeReached()) {
			leds = leds ^ (1 << 2);
		}
	}
}

/**
 * Arbeitet wie task6(), verwendet für das Lauflicht aber ein Objekt
 * der Klasse CPolledTimer.
 */
void task8() {
	keys.mode(PullDown);

	// Taktgeber für das Lauflicht
	CPolledTimer chasingLightTimer(1000);
	CDebouncer advKey(&keys, 500);
	int8_t previousKeyStates = advKey.read();
	while (true) {
		// eine LED schaltet beim Drücken eines Tasters um
		int8_t newKeyStates = advKey.read();
		int8_t keyPushed = ~previousKeyStates & newKeyStates;

		// LEDs Status aktualisieren
		leds = leds ^ keyPushed;
		previousKeyStates = newKeyStates;

		// ist die Zielzeit erreicht...
		if (chasingLightTimer.timeReached()) {
			// Lauflicht weiterschieben, nach LED 7 wieder bei LED 0 beginnen
			leds = leds << 1;
			if (leds == 0x80) {
				thread_sleep_for(500);
				leds = 0x01;
			}

			// wenn alle LEDs aus...
			if (leds == 0x00) {
				// 4 erste LEDs an
				leds = 0x0f;
			}
		}
	}
}

/**
 * Realisiert ein Lauflicht, dessen Geschwindigkeit und Richtung über die
 * Taster eingestellt und auf den LEDs 0 bis 3 angezeigt werden.
 */
void task9() {
	keys.mode(PullDown);

	// die Geschwindigkeit des Lauflichts
	int8_t statusVelocity = 0;

	// Status der LED
	uint8_t moveLed = 1;

	// Wartezeit anpassen
	CPolledTimer timer(250);

	// Taster entprellen
	CDebouncer advKey(&keys, 500);
	int8_t previousKeyStates = advKey.read();
	int8_t previousVelocity = 0;
	while (true) {
		// Taster gedrueckt?
		int8_t newKeyStates = advKey.read();
		int8_t keyPushed = ~previousKeyStates & newKeyStates;

		// wenn die Geschwindigkeit die Grenze erreicht...
		if (statusVelocity > 7) {
			statusVelocity = 7;
		}
		if (statusVelocity < -7) {
			statusVelocity = -7;
		}

		// wenn Taster 4 gedrueckt wird...
		if ((keyPushed & 0x10) && statusVelocity < 7) {
			// erhöht die Geschwindigkeit um 1
			statusVelocity++;
		}

		// wenn Taster 5 gedrueckt wird...
		if ((keyPushed & 0x20) && statusVelocity > -7) {
			// vermindert die Geschwindigkeit um 1
			statusVelocity--;
		}

		// wird Taster 6 gedrueckt...
		if (keyPushed & 0x40) {
			// ändert sich das Vorzeichen der Geschwindigkeit
			statusVelocity = -statusVelocity;
		}

		// werden 4 erste Taster gedrueckt...
		if (keyPushed & 0x0f) {
			statusVelocity = (statusVelocity & 0x0f) ^ (keyPushed & 0x0f);
		}
		previousKeyStates = newKeyStates;

		// ändert sich die Geschwindigkeit...
		if (statusVelocity != previousVelocity) {
			if (statusVelocity != 0) {
				// neue Wartezeit setzen
				timer.updateWaitTime(abs(statusVelocity) * 250);
			}
			previousVelocity = statusVelocity;
		}

		// wird Zielzeit erreicht...
		if (statusVelocity != 0 && timer.timeReached()) {
			// LEDs leuchten von links nach rechts wenn Geschwindigkeit positiv
			if (statusVelocity > 0) {
				moveLed = moveLed >> 1;
				if (moveLed == 0) {
					moveLed = 8;
				}
			} else if (statusVelocity < 0) {
				// LEDs leuchten von rechts nach links wenn Geschwindigkeit
				// negativ
				moveLed = moveLed << 1;
				if (moveLed > 8) {
					moveLed = 1;
				}
			}
		}

		// LED anzeigen
		uint8_t displayVelocity = (uint8_t) statusVelocity & 0x0f;
		if (statusVelocity != 0) {
			// bits 4-7 zeigen die laufende LED an, bits 0-3 zeigen die
			// aktuelle Geschwindigkeit an
			leds = ((moveLed << 4) & 0xf0) | displayVelocity;
		} else {
			leds = displayVelocity;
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

	// Pull-down-Widerstände der Taster einschalten
	keys.mode(PullDown);

	// Aufruf der Funktion, die die Lösung der gerade bearbeiteten Aufgabe
	// implementiert.
	// task1();
	// task2();
	// task3();
	// task4();
	// task5();
	// task6();
	// task7();
	// task8();
	task9();

	/*
	 * Normalerweise endet der Aufruf einer der Funktionen task1(), task2(),
	 * etc. nie, d.h. der nachfolgende Code wird nie ausgeführt. Für den
	 * Fall, dass Ihnen bei der Implementierung einer der Funktionen ein
	 * Fehler unterläuft, ist hier "sicherheitshalber" noch mal eine
	 * Endlossschleife.
	 */
	while (true) {
	}
}

