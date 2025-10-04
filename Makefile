# Makefile pour bootloader sécurisé ATmega328P (section NRWW uniquement)

MCU = atmega328p
CC = avr-gcc
OBJCOPY = avr-objcopy

F_CPU = 16000000UL
CFLAGS = -mmcu=$(MCU) -Os -Wall -std=c99 -DF_CPU=$(F_CPU)

INCLUDES = -Ibootloader

SRC = \
    bootloader/bootloader.c \
    bootloader/uart.c \
    bootloader/flash_utils.c\
	bootloader/verifier/verifier.c\
	bootloader/verifier/

OBJ = $(SRC:.c=.o)
TARGET = bootloader.elf
HEX = bootloader.hex

all: $(HEX)

$(HEX): $(TARGET)
	$(OBJCOPY) -O ihex -R .eeprom $< $@

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -Wl,--section-start=.text=0x7000 -nostartfiles -o $@ $^

# ^ Cette option force le bootloader à être linké à 0x7000 (si section boot = 1K = 0x400)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET) $(HEX)
