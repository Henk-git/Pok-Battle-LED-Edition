MCU    = atmega328p
F_CPU  = 16000000UL
CC     = avr-gcc
OBJCPY = avr-objcopy
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -I src
SRC    = src/main.c src/uart.c src/matrix.c src/input.c src/game.c

main.elf: $(SRC)
	$(CC) $(CFLAGS) -o $@ $^

main.hex: main.elf
	$(OBJCPY) -O ihex -R .eeprom $< $@

flash: main.hex
	avrdude -p m328p -c usbasp -U flash:w:$<

clean:
	rm -f main.elf main.hex

.PHONY: flash clean