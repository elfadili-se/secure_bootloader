MCU = atmega328p
CC = avr-gcc
OBJCOPY = avr-objcopy

F_CPU = 16000000UL
CFLAGS = -mmcu=$(MCU) -Os -Wall -std=c99 -DF_CPU=$(F_CPU) -DuECC_ENABLE_VLI_API=1 -fdata-sections -ffunction-sections
LDFLAGS = -Wl,--gc-sections \
          -Wl,--section-start=.text=0x0200
CFLAGS += -ffunction-sections -fdata-sections
LDFLAGS += -Wl,--gc-sections


INCLUDES = -I../crypto


SRC = verifier.c \
      crypto/ecc.c

OBJ = $(SRC:.c=.o)
TARGET = verifier_app.elf
HEX = verifier_app.hex

all: $(HEX)

$(HEX): $(TARGET)
	$(OBJCOPY) -O ihex -R .eeprom $< $@

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(INCLUDES) -Wl,--section-start=.text=0x0200 -o $@ $^ 


%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET) $(HEX)
