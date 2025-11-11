CC      := gcc
CFLAGS  := -std=c17 -O2 -Wall -Wextra -Wpedantic
LDFLAGS :=
LDLIBS  :=

CMOCKA_CFLAGS := $(shell pkg-config --cflags cmocka 2>/dev/null)
CMOCKA_LIBS   := $(shell pkg-config --libs   cmocka 2>/dev/null)
ifeq ($(CMOCKA_LIBS),)
  CMOCKA_LIBS := -lcmocka
endif

.PHONY: all clean test test-detab test-entab

all: detab entab test_cmocka_detab test_cmocka_entab

# -------- detab (from your previous setup) --------
detab: detab_main.o detab_lib.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS) $(LDLIBS)

detab_main.o: detab_main.c detab.h
	$(CC) $(CFLAGS) -c $<

detab_lib.o: detab_lib.c detab.h
	$(CC) $(CFLAGS) -c $<

test_cmocka_detab: test_detab_cmocka.c detab_lib.o detab.h
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) -o $@ detab_lib.o test_detab_cmocka.c $(LDFLAGS) $(CMOCKA_LIBS)

# -------- entab (new) --------
entab: entab_main.o entab_lib.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS) $(LDLIBS)

entab_main.o: entab_main.c entab.h
	$(CC) $(CFLAGS) -c $<

entab_lib.o: entab_lib.c entab.h
	$(CC) $(CFLAGS) -c $<

test_cmocka_entab: test_entab_cmocka.c entab_lib.o entab.h
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) -o $@ entab_lib.o test_entab_cmocka.c $(LDFLAGS) $(CMOCKA_LIBS)


# --- property tests ---
test_cmocka_props: test_props_cmocka.c detab_lib.o entab_lib.o detab.h entab.h
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) -o $@ detab_lib.o entab_lib.o test_props_cmocka.c $(LDFLAGS) $(CMOCKA_LIBS)


# -------- aggregate --------
test: test-detab test-entab test-props

test-detab: test_cmocka_detab
	./test_cmocka_detab
test-entab: test_cmocka_entab
	./test_cmocka_entab
test-props: test_cmocka_props
	./test_cmocka_props


clean:
	rm -f detab entab *.o test_cmocka_detab test_cmocka_entab
