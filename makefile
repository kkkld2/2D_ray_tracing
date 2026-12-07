CC	:= gcc
CFLAGS	:= -Wall -Wextra
LDFLAGS	:= -lSDL3 -lm

TARGET	:= raycast.out 
SRC		:= main.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
