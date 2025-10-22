CC = gcc
CFLAGS = -std=c11 -Wall -Werror -Wextra
TARGET = modules_db

SOURCES = modules_db.c shared.c modules.c levels.c status_events.c
OBJECTS = $(SOURCES:.c=.o)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $(OBJECTS)

%.o: %.c
	$(CC) $(CFLAGS) -c $<

build_db: $(TARGET)

clean:
	rm -f $(OBJECTS) $(TARGET) *.db

.PHONY: build_db clean