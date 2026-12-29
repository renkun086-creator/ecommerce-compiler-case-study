CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Werror -O2
TARGET  := build/ecommerce
SRC     := src/ecommerce.c

.PHONY: all run test clean

all: $(TARGET)

$(TARGET): $(SRC)
	@mkdir -p build
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

run: $(TARGET)
	./$(TARGET)

test: $(TARGET)
	@bash tests/test_ecommerce.sh ./$(TARGET)

clean:
	rm -rf build
