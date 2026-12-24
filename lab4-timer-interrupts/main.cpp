#include "mbed.h"
#include "main.h"
#include "breadboard.h"
#include "CExponentialFilter.h"
#include "CPwmGenerator1.h"
#include "CPwmGenerator2.h"
#include "CPwmGenerator3.h"
#include "CPwmGenerator4.h"
#include "CSevenSegmentDisplay.h"
#include "CPolledTimer.h"
#include "CDebouncer.h"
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

/**
 * Realisiert mit CPwmGenerator1 auf PC6 ein PWM-Signal. Zusätzlich
 * werden die Bits 15-10 des Zählerstands auf den LEDs
 * ausgegeben.
 */
void task1() {
	// Die LEDs werden flexibler verwendet als in den vorherigen Laboren
	// und daher nicht als globales Objekt definiert sondern nach Bedarf
	// in den verschiedenen Tasks.
	BusOut leds(BB_LED_0, BB_LED_1, BB_LED_2, BB_LED_3, BB_LED_4, BB_LED_5);

	CPwmGenerator1 fixedGenerator;

	while (true) {
		// Bits 15-10 von CNT auf LEDs 5-0 anzeigen.
		leds = (TIM3->CNT >> 10) & 0x3f;
	}
}

/**
 * Wie task1(). In der Funktion wird ein Objekt vom Typ CPwmGenerator2 erzeugt,
 * das Signal wird mit gewünschten Tastgrad gesetzt. Der Wert des ADC wird
 * geglättet
 */
void task2() {
	// Die LEDs werden flexibler verwendet als in den vorherigen Laboren
	// und daher nicht als globales Objekt definiert sondern nach Bedarf
	// in den verschiedenen Tasks.
	BusOut leds(BB_LED_0, BB_LED_1, BB_LED_2, BB_LED_3, BB_LED_4, BB_LED_5);
	CPwmGenerator2 flexibleGenerator;

	// exponentieller Glättungsfilter
	CExponentialFilter filter(0.05);

	// Den Wert des ADCs glätten
	float value = poti.read();
	filter = filter << value;
	while (true) {
		// Bits 15-10 von CNT auf LEDs 5-0 anzeigen.
		leds = (TIM3->CNT >> 10) & 0x3f;
		flexibleGenerator.setDutyCycle(static_cast<uint8_t>(filter * 100));
	}
}

/**
 * Wie task1(). In der Funktion wird ein Objekt vom Typ CPwmGenerator3 mit
 * einer Periodendauer von 20ms erzeugt
 */
void task3() {
	// Die LEDs werden flexibler verwendet als in den vorherigen Laboren
	// und daher nicht als globales Objekt definiert sondern nach Bedarf
	// in den verschiedenen Tasks.
	BusOut leds(BB_LED_0, BB_LED_1, BB_LED_2, BB_LED_3, BB_LED_4, BB_LED_5);
	CPwmGenerator3 flexibleGenerator(20000);

	// exponentieller Glättungsfilter
	CExponentialFilter filter(0.05);

	while (true) {
		// Bits 15-10 von CNT auf LEDs 5-0 anzeigen.
		leds = (TIM3->CNT >> 10) & 0x3f;

		// Den Wert des ADCs glätten
		float value = poti.read();
		filter = filter << value;
		flexibleGenerator.setDutyCycle(static_cast<uint8_t>(filter * 100));
	}
}

/**
 * Wie task3(). In der Funktion wird ein Objekt vom Typ CPwmGenerator3 mit
 * einer Periodendauer von 20ms erzeugt
 */
void task4() {
	// Die LEDs werden flexibler verwendet als in den vorherigen Laboren
	// und daher nicht als globales Objekt definiert sondern nach Bedarf
	// in den verschiedenen Tasks.
	BusOut leds(BB_LED_0, BB_LED_1, BB_LED_2, BB_LED_3, BB_LED_4, BB_LED_5);
	CPwmGenerator4 flexibleGenerator(20000);

	// exponentieller Glättungsfilter
	CExponentialFilter filter(0.05);

	// ein Objekt vom Typ DigitalOut, das LED7 ansteuert
	DigitalOut led7(BB_LED_7);
	flexibleGenerator.setPwmOut(&led7);

	while (true) {
		// Bits 15-10 von CNT auf LEDs 5-0 anzeigen.
		leds = (TIM3->CNT >> 10) & 0x3f;

		// Den Wert des ADCs glätten
		float value = poti.read();
		filter = filter << value;
		flexibleGenerator.setDutyCycle(static_cast<uint8_t>(filter * 100));
	}
}

/**
 * Zeigt die letzten vier Stellen der Matrikelnummer an. Das Multiplexing
 * der Anzeige erfolgt vollständig im Interrupt-Handler von Timer 10.
 */
void task5() {
	// Objekt von Typ CShiftRegisterOutputExtender erzeugen
	CShiftRegisterOutputExtender ssdSegments(&ssdSerialData,
			&ssdShiftRegisterClock, &ssdBufferRegisterClock);
	DigitalOut *digits[] = { &ssdDigit0, &ssdDigit1, &ssdDigit2, &ssdDigit3 };

	// ein Objekt ssd vom Typ CSevenSegmentDisplay
	CSevenSegmentDisplay ssd(&ssdSegments, digits);

	// Zeigt die letzten vier Stellen der Matrikelnummer (1137903) an
	ssd = 7903;
	// Die Helligkeit wird 33% eingestellt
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
 * Wie task5(). Die Einstellung der Helligkeit wird eine Ein-Knopf-Steuerung realisiert
 */
void task6() {
	// Objekt von Typ CShiftRegisterOutputExtender erzeugen
	CShiftRegisterOutputExtender ssdSegments(&ssdSerialData,
			&ssdShiftRegisterClock, &ssdBufferRegisterClock);
	DigitalOut *digits[] = { &ssdDigit0, &ssdDigit1, &ssdDigit2, &ssdDigit3 };

	// ein Objekt ssd vom Typ CSevenSegmentDisplay
	CSevenSegmentDisplay ssd(&ssdSegments, digits);

	// Ausführung der Steuerung jede 50ms
	CPolledTimer timer(50);

	// Der linke Taster, der die Helligkeit der Anzeige steuert
	CDebouncer controlButton(&keys);

	// Die Helligkeit wird 33% eingestellt
	ssd.setBrightness(33);
	ssd = ssd.getBrightness();

	// Richtung der Helligkeitsänderung: +1 heller, -1 = dunkler
	int step = 1;

	while (true) {
		// Alle 50 ms, solange der Taster 7 gedrückt ist, Helligkeit ändert
		if (timer.timeReached() && (controlButton.read() & 0x80)) {
			ssd.setBrightness(ssd.getBrightness() + step);
			ssd = ssd.getBrightness();

			// wird das Maximum erreicht
			if (ssd.getBrightness() >= 100) {
				step = -1;
			}

			// wird das Minimum erreicht
			if (ssd.getBrightness() <= 5) {
				step = 1;
			}
		}
	}
}
/**
 * Funktion, die der Timer 3 IRQ Handler aufrufen soll. Ermöglicht
 * die Konfiguration unterschiedlicher effektiver IRQ Handler je
 * nach Nutzung des Timers.
 *
 * Die aufzurufende Funktion muss im Rahmen der Konfiguration des
 * Interrupts zugewiesen werden.
 */
function<void()> activeTIM3_IRQHandler;

/**
 * Interrupt-Handler für Timer 3. Der Handler ruft die Funktion auf,
 * die der globalen Variablen activeTIM3_IRQHandler zugewiesen wurde.
 */
extern "C" void TIM3_IRQHandler() {
	activeTIM3_IRQHandler();
}

/**
 * Funktion, die der Timer 10 IRQ Handler aufrufen soll. Ermöglicht
 * die Konfiguration unterschiedlicher effektiver IRQ Handler je
 * nach Nutzung des Timers.
 *
 * Die aufzurufende Funktion muss im Rahmen der Konfiguration des
 * Interrupts zugewiesen werden.
 */
function<void()> activeTIM10_IRQHandler;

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
	// task1();
	// task2();
	// task3();
	// task4();
	// task5();
	task6();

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

