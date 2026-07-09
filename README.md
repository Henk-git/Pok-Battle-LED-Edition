# PokéBattle – LED Edition

```
      ╔══════════════════════════════╗
      ║  POKÉBATTLE  ·  LED EDITION  ║
      ║  ATmega328P  ·  C · MAX7219  ║
      ╚══════════════════════════════╝

    ┌─ Enemy HP ─────────────────────┐
    │ ████████                       │  Row 0
    │                                │  Row 1
    │   ██ ██                        │  Row 2  ← Enemy Sprite
    │    ████                        │  Row 3
    │    ████                        │  Row 4  ← Player Sprite
    │   ██ ██                        │  Row 5
    │                                │  Row 6
    │ █                             │  Row 7  ← Cursor (Attack 1)
    └────────────────────────────────┘
```

Turn-based Pokémon battle game on a 8×8 LED matrix.  
Wähle Angriffe mit dem Joystick, bestätige mit dem Button – der Gegner kontert automatisch.

---

## Hardware

| Komponente | Anschluss | Rolle |
|---|---|---|
| ATmega328P (16 MHz) | – | Microcontroller |
| MAX7219 + 8×8 LED Matrix | SPI: PB3(MOSI), PB5(SCK), PB2(CS) | Display |
| Joystick (X-Achse) | ADC0 (PC0) | Angriff wählen |
| Taster | INT0 (PD2) | Auswahl bestätigen |
| USB→Serial (z. B. CH340) | PD0(RX), PD1(TX) | Terminalausgabe |
| USBasp | ISP-Anschluss | Programmieren |

### Schaltplan (vereinfacht)

```
                  ┌───────────────┐
                  │   MAX7219     │
                  │  ┌─────────┐  │
  PB3 ──MOSI ────▶│  │ 8×8 LED │  │
  PB5 ──SCK  ────▶│  │ Matrix  │  │
  PB2 ──CS   ────▶│  └─────────┘  │
                  └───────────────┘

  PC0 ────────────┐
                  │  Joystick (X)
  GND ────────────┘

  PD2 ────┬───────┐
          ╱       │
          ╲ 10kΩ  │
          ╱       │
          └───────┤
                  │  Taster
  GND ────────────┘

  PD0 (TX) ──────▶ USB→Serial RX
  PD1 (RX) ◀────── USB→Serial TX

  ISP ──── USBasp ────▶ PC
```

---

## Installation

### 1. Source Code herunterladen

**Variante A – ZIP von GitHub:**
```
1. Repository öffnen: https://github.com/DEIN_USER/Pok-Battle-LED-Edition
2. Auf "Code" → "Download ZIP" klicken
3. ZIP entpacken:
   unzip Pok-Battle-LED-Edition-main.zip
   cd Pok-Battle-LED-Edition-main
```

**Variante B – Git klonen:**
```
git clone https://github.com/DEIN_USER/Pok-Battle-LED-Edition.git
cd Pok-Battle-LED-Edition
```

### 2. Toolchain installieren

**Linux (Debian/Ubuntu):**
```bash
sudo apt update
sudo apt install gcc-avr avr-libc avrdude make
```

**macOS (Homebrew):**
```bash
brew install avr-gcc avrdude make
```

**Windows (MSYS2):**
```bash
pacman -S mingw-w64-ucrt-x86_64-avr-gcc avr-libc avrdude make
```

### 3. Kompilieren

```bash
make
```

Erwartete Ausgabe:
```
avr-gcc -mmcu=atmega328p -DF_CPU=16000000UL -Os -Wall -I src -o main.elf src/main.c src/uart.c src/matrix.c src/input.c src/game.c
avr-objcopy -O ihex -R .eeprom main.elf main.hex
```

Bei Erfolg liegt `main.hex` vor.

### 4. Auf den Mikrocontroller flashen

**Mit USBasp:**
```bash
make flash
```

Erwartete Ausgabe:
```
avrdude -p m328p -c usbasp -U flash:w:main.hex

avrdude: AVR device initialized and ready
avrdude: reading input file "main.hex"
avrdude: writing flash (XXXX bytes):
avrdude: XXXX bytes of flash written
avrdude: verifying flash memory against main.hex
avrdude: verification successful
avrdude done.  Thank you.
```

**Mit Arduino als ISP:**
```bash
avrdude -p m328p -c arduino -P /dev/ttyUSB0 -b 19200 -U flash:w:main.hex
```

(Port anpassen: `/dev/ttyUSB0`, `COM3`, `/dev/cu.usbmodem*`)

### 5. Terminal verbinden

Serielle Schnittstelle öffnen – **115200 Baud, 8N1:**

```bash
# Linux
screen /dev/ttyUSB0 115200

# macOS
screen /dev/cu.usbserial-XXXX 115200

# Windows (PuTTY)
# Serial → COM3 → 115200 → 8N1
```

Korrekte Ausgabe beim Start:
```
=== POKEBATTLE START ===
Your HP: 8 | Enemy HP: 8
```

---

## Spielablauf

```
                    ┌──────────┐
                    │   IDLE   │  ← Startbildschirm
                    └────┬─────┘
                         │ Button drücken
                    ┌────▼─────┐
                    │ ATTACK   │  ← Joystick links/rechts = Cursor
                    │ SELECT   │     Button drücken = bestätigen
                    └────┬─────┘
                         │
                    ┌────▼─────┐
                    │ PLAYER   │  ← Schaden am Gegner, HP-Balken blinkt
                    │ ATTACKS  │
                    └────┬─────┘
                         │ 600 ms Pause
                    ┌────▼─────┐
                    │ ENEMY    │  ← Gegner wählt zufälligen Angriff
                    │ ATTACKS  │     HP-Balken blinkt
                    └────┬─────┘
                         │
                    ┌────▼──────┐
                    │  CHECK    │
                    │  RESULT   ├──→ WIN / LOSE → GAME_OVER → 3s → IDLE
                    └────┬──────┘
                         │ (HP > 0)
                         └──→ ATTACK SELECT
```

### Steuerung

| Aktion | Eingabe | Effekt |
|---|---|---|
| Cursor nach links | Joystick ← | Vorherigen Angriff wählen |
| Cursor nach rechts | Joystick → | Nächsten Angriff wählen |
| Bestätigen | Button drücken | Gewählten Angriff ausführen |

### Angriffe

| Angriff | Schaden |
|---|---|
| TACKLE | 10 |
| THUNDERSHOCK | 25 |
| QUICK ATTACK | 15 |

---

## Matrix-Layout

```
Zeile  Inhalt
────── ─────────────────────────────────────
  0    ████████   ← Gegner-HP (8 LEDs = volle HP)
  1    ········   ← (frei)
  2    ·██·██··   ← Gegner-Sprite
  3    ··████··
  4    ··████··   ← Spieler-Sprite
  5    ·██·██··
  6    ········   ← (frei)
  7    █·······   ← Cursor (Bit 0, 3 oder 6 für Attacke 1-3)
```

---

## Projektstruktur

```
├── src/
│   ├── main.c      # Game-Loop, State Machine
│   ├── uart.c/.h   # USART-Init & Ausgabe (115200 Baud)
│   ├── matrix.c/.h # MAX7219 SPI-Treiber
│   ├── input.c/.h  # Joystick (ADC) & Button (INT0)
│   └── game.c/.h   # Kampflogik, HP, RNG
├── Makefile         # Build-System
├── CLAUDE.md        # Projektspezifikation
└── README.md
```

---

## Build-Kommandos

| Befehl | Wirkung |
|---|---|
| `make` | `main.hex` kompilieren |
| `make flash` | Auf ATmega328P flashen (USBasp) |
| `make clean` | Build-Artefakte löschen |

---

## Technische Daten

| Parameter | Wert |
|---|---|
| Mikrocontroller | ATmega328P |
| Taktfrequenz | 16 MHz |
| Sprache | C (C99) |
| Compiler | avr-gcc |
| Programmer | USBasp (ISP) |
| Display | MAX7219 + 8×8 LED Matrix |
| Terminal | USART 115200 8N1 |
| Spannungsversorgung | 5 V (über USBasp oder Arduino-Board) |