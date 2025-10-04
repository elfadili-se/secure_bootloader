# Nom du microcontrôleur
MCU = atmega328p

# Outils
CC = avr-gcc
OBJCOPY = avr-objcopy

# Options de compilation
CFLAGS = -mmcu=$(MCU) -Os -Wall
F_CPU = -DF_CPU=16000000UL

# Cible par défaut
all: firmware.bin

# Compilation vers ELF
firmware.elf: firmware.c
	$(CC) $(CFLAGS) $(F_CPU) -o $@ $<

# Génération du fichier binaire
firmware.bin: firmware.elf
	$(OBJCOPY) -O binary $< $@

# Nettoyage
clean:
	rm -f *.elf *.bin
# Makefile pour générer firmware.hex et firmware.bin

