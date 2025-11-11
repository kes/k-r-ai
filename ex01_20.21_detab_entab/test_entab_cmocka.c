#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <string.h>
#include "entab.h"

static void test_exact_8_spaces_to_tab(void **state) {
    (void)state;
    char out[128];
    entab_line("        X\n", out, 8); // 8 spaces then X
    assert_string_equal("\tX\n", out);
}

static void test_after_char_to_tab(void **state) {
    (void)state;
    char out[128];
    entab_line("a       b\n", out, 8); // 'a' + 7 spaces reaches col 8
    assert_string_equal("a\tb\n", out);
}

static void test_two_runs(void **state) {
    (void)state;
    char out[128];
    entab_line("ab      cd      e\n", out, 8); // 6 spaces from col 2 -> 8, then 6 again
    assert_string_equal("ab\tcd\te\n", out);
}

static void test_short_spaces_no_tab(void **state) {
    (void)state;
    char out[128];
    entab_line("abc   d\n", out, 8); // from col 3, 3 spaces < distance to stop (5)
    assert_string_equal("abc   d\n", out); // remains spaces
}

static void test_custom_width_4(void **state) {
    (void)state;
    char out[128];
    entab_line("a   b   c\n", out, 4);
    assert_string_equal("a\tb\tc\n", out);
}

static void test_cr_resets(void **state) {
    (void)state;
    char out[128];
    entab_line("ABC\r    Z\n", out, 8); // CR resets; 4 spaces from col 0 -> no tab
    assert_string_equal("ABC\r    Z\n", out);
}

static void test_literal_tabs_passthrough(void **state) {
    (void)state;
    char out[128];
    entab_line("A\tB\n", out, 8); // input contains tab; we pass it through
    assert_string_equal("A\tB\n", out);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_exact_8_spaces_to_tab),
        cmocka_unit_test(test_after_char_to_tab),
        cmocka_unit_test(test_two_runs),
        cmocka_unit_test(test_short_spaces_no_tab),
        cmocka_unit_test(test_custom_width_4),
        cmocka_unit_test(test_cr_resets),
        cmocka_unit_test(test_literal_tabs_passthrough),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
