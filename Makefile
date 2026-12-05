CC      ?= gcc
PKGS    := gtk+-3.0
CFLAGS  := -std=c11 -Wall -Wextra -O2 $(shell pkg-config --cflags $(PKGS))
LIBS    := $(shell pkg-config --libs $(PKGS))
SRC     := main.c dict.c spellchecker.c translit.c \
           rules_base.c rule_e.c rule_y.c hardness.c
OBJ     := $(SRC:.c=.o)
TARGET  := nasiyri                          # <<< было iske_imlya

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) -o $@ $(OBJ) $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJ) $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run