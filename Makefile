.POSIX:

include config.mk

SRC = src/main.c src/tokeniser.c src/logger.c src/parser.c
OBJ = $(SRC:.c=.o)

CFLAGS = -Wall -Wextra -pedantic -Iinclude
LDFLAGS =

.PHONY: all
all: edxp

.PHONY: clean 
clean:
	rm -f $(OBJ) edxp

.PHONY: install
install: edxp
	mkdir -p $(DESTDIR)$(PREFIX)/bin
	cp -f edxp $(DESTDIR)$(PREFIX)/bin
	chmod 755 $(DESTDIR)$(PREFIX)/bin/edxp

.PHONY: uninstall
uninstall:
	rm -f $(DESTDIR)$(PREFIX)/bin/edxp

.PHONY: run
run: all
	./edxp ./test.edxp

.c.o:
	$(CC) $(CFLAGS) -c $< -o $@

edxp: $(OBJ)
	$(CC) $(LDFLAGS) $(OBJ) -o $@
