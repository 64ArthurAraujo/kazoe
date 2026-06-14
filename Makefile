CC = gcc
CFLAGS = -g

C_SOURCES = $(wildcard src/*.c)
HEADERS = $(wildcard src/*.h)
OBJECTS = $(C_SOURCES:src/%.c=%.o)

CLEAN_TARGETS = $(wildcard *.o)

TARGET = kazoe
INSTALL_PATH = /usr/local/bin

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: src/%.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

install: $(TARGET)
	install -m 755 $(TARGET) $(INSTALL_PATH)/$(TARGET)

uninstall:
	rm -f $(INSTALL_PATH)/$(TARGET)

clean:
	rm -f $(CLEAN_TARGETS) $(TARGET)

.PHONY: all clean