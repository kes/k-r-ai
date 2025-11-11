#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "detab.h"
#include "entab.h"

#ifndef TABW
#define TABW 8
#endif

/* ---- Helpers ---- */

static void rand_seed(unsigned seed) {
    /* Make seeds explicit for reproducibility in CI */
    srand(seed);
}

/* Generate a random line with a mix of spaces, tabs, visible chars and EOLs.
   We keep it simple: ASCII letters, spaces, tabs, and occasional CR/LF.
   Returns length; writes NUL-terminated string into buf. */
static size_t gen_random_line(char *buf, size_t cap, int allow_tabs, int allow_crlf) {
    assert_non_null(buf);
    assert_in_range(cap, 2, 65536);

    size_t len = 0;
    const char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    size_t alphaN = sizeof(alphabet) - 1;

    /* random length up to ~200 chars */
    size_t target = (size_t)(rand() % 200) + 1;

    while (len + 1 < cap && len < target) {
        int r = rand() % 100;
        char c;
        if (r < 60) { /* mostly letters */
            c = alphabet[rand() % alphaN];
        } else if (r < 85) { /* spaces */
            c = ' ';
        } else if (r < 90 && allow_tabs) { /* tabs */
            c = '\t';
        } else if (r < 92 && allow_crlf) { /* CR */
            c = '\r';
        } else if (r < 95 && allow_crlf) { /* LF */
            c = '\n';
        } else { /* punctuation */
            const char punct[] = "._-+*/()[]{}:,;!@#%^&|";
            c = punct[rand() % (sizeof(punct) - 1)];
        }
        buf[len++] = c;
    }
    /* Ensure line ends with \n sometimes to exercise resets */
    if (allow_crlf && len + 1 < cap && (rand() % 3 == 0)) {
        buf[len++] = '\n';
    }
    buf[len] = '\0';
    return len;
}

/* Fully detab, then entab, then detab again into out buffer(s) */
static void detab_entab_detab(const char *in, char *out1, char *out2, int tabw) {
    char tmp1[32768];
    char tmp2[32768];

    detab_line(in, tmp1, tabw);          /* D(s) */
    entab_line(tmp1, tmp2, tabw);        /* E(D(s)) */
    detab_line(tmp2, out2, tabw);        /* D(E(D(s))) */
    /* Also return D(s) in out1 for comparison */
    strcpy(out1, tmp1);
}

/* Assert no tabs present */
static void assert_no_tabs(const char *s) {
    assert_non_null(s);
    for (const unsigned char *p = (const unsigned char*)s; *p; ++p) {
        assert_true(*p != '\t');
    }
}

/* ---- Properties ---- */

/* P1: detab(entab(detab(s))) == detab(s) */
static void prop_roundtrip_equivalence(void **state) {
    (void)state;
    char in[4096];
    char d1[32768];
    char d2[32768];

    rand_seed(12345); /* fixed seed for reproducibility */
    for (int i = 0; i < 200; ++i) {
        gen_random_line(in, sizeof in, /*allow_tabs=*/1, /*allow_crlf=*/1);
        detab_entab_detab(in, d1, d2, TABW);
        assert_string_equal(d1, d2);
    }
}

/* P2: detab output never contains tabs */
static void prop_detab_no_tabs(void **state) {
    (void)state;
    char in[4096];
    char out[32768];

    rand_seed(67890);
    for (int i = 0; i < 200; ++i) {
        gen_random_line(in, sizeof in, /*allow_tabs=*/1, /*allow_crlf=*/1);
        detab_line(in, out, TABW);
        assert_no_tabs(out);
    }
}

/* P3 (optional sanity): detab is idempotent on already-detabbed strings */
static void prop_detab_idempotent(void **state) {
    (void)state;
    char in[4096];
    char d1[32768];
    char d2[32768];

    rand_seed(13579);
    for (int i = 0; i < 200; ++i) {
        /* Generate strings WITHOUT tabs; detab should be a no-op (modulo CR/LF handling). */
        gen_random_line(in, sizeof in, /*allow_tabs=*/0, /*allow_crlf=*/1);
        detab_line(in, d1, TABW);
        detab_line(d1, d2, TABW);
        assert_string_equal(d1, d2);
    }
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(prop_roundtrip_equivalence),
        cmocka_unit_test(prop_detab_no_tabs),
        cmocka_unit_test(prop_detab_idempotent),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
