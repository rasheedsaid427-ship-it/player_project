CC      = gcc
CFLAGS  = -Wall -Wextra -g \
           -I./include \
           $(shell sdl2-config --cflags)
LDFLAGS = $(shell sdl2-config --libs) \
           -lSDL2_image \
           -lSDL2_ttf \
           -lm

TARGET  = game
SRC     = src/main.c \
          src/player.c
OBJ     = $(SRC:.c=.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $^ -o $@ $(LDFLAGS)

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	./$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET)
