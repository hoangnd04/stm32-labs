# STM32 Labs

Fünf Embedded-Projekte in C++ auf dem STM32 Nucleo-F401RE. Sie bauen aufeinander auf: von einfachen LEDs und Tastern bis zu einem digitalen Voltmeter und einer Uhr.

Die Projekte sind im Mikroprozessoren-Labor an der Hochschule Darmstadt (Fachbereich EIT) entstanden.

## Projekte

| Ordner | Projekt | Themen |
|---|---|---|
| `lab1-gpio` | Lauflicht mit einstellbarer Geschwindigkeit und Richtung | GPIO, Bit-Operationen, Entprellen |
| `lab2-7segment-adc` | Spannung messen und auf einer 7-Segment-Anzeige zeigen | ADC, Multiplexing, digitale Filter |
| `lab3-voltmeter` | Digitales Voltmeter, bedienbar mit Tastern oder am PC | UART, Klassenentwurf |
| `lab4-timer-interrupts` | Anzeige per Interrupt mit einstellbarer Helligkeit | Hardware-Timer, Interrupts, PWM |
| `lab5-optimization-rtc` | Schnellere Datenübertragung und eine Uhr | BSRR-Register, Compiler-Optimierung, RTC |

## Highlight: Digitales Voltmeter

Das Voltmeter aus `lab3-voltmeter` misst Spannungen von 0 bis 3,3 V.

- Einzelmessung oder laufende Messung alle 100 ms, mit Hold-Funktion
- Anzeige des Messwerts auf der 7-Segment-Anzeige
- LEDs zeigen den Wert als Balken, BCD-Zahl oder Binärzahl
- Bedienung mit Tastern oder über die serielle Schnittstelle

## Hardware

- STM32 Nucleo-F401RE
- 4-stellige 7-Segment-Anzeige mit Schieberegister SN74HC595
- 8 LEDs, 8 Taster und ein Potentiometer

## Software

- C++ mit Mbed OS
- Direkter Zugriff auf Register (CMSIS)

## Hinweis

Mbed OS und die von der Hochschule vorgegebenen Klassen (z. B. `CDebouncer` und `CRtc`) sind nicht enthalten. Deshalb lassen sich die Projekte nicht direkt kompilieren.
