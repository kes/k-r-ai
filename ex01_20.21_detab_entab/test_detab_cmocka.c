// test_detab_cmocka.c
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <string.h>
#include "detab.h"

static void test_basic_single_tab(void **state) {
    (void)state;
    char out[128];
    detab_line("a\tb\n", out, 8);
    assert_string_equal("a       b\n", out); // 'a' at col 0 -> 7 spaces
}

static void test_tab_at_boundary(void **state) {
    (void)state;
    char out[128];
    detab_line("abcdefgh\tZ\n", out, 8);
    assert_string_equal("abcdefgh        Z\n", out); // tab from col 8 -> 8 spaces
}

static void test_multiple_tabs(void **state) {
    (void)state;
    char out[128];
    detab_line("\t\tX\n", out, 8);
    assert_string_equal("                X\n", out); // two tabs from col 0 -> 16 spaces
}

static void test_mixed(void **state) {
    (void)state;
    char out[128];
    detab_line("ab\tcd\te\n", out, 8);
    assert_string_equal("ab      cd      e\n", out); // 'ab' col2 ->6, 'cd' col10 ->6
}

static void test_custom_width_4(void **state) {
    (void)state;
    char out[128];
    detab_line("a\tb\tc\n", out, 4);
    assert_string_equal("a   b   c\n", out);
}

static void test_cr_resets_column(void **state) {
    (void)state;
    char out[128];
    detab_line("ABC\r\tZ\n", out, 8);
    // we preserve \r in output and reset col before tab
    assert_string_equal("ABC\r        Z\n", out);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_basic_single_tab),
        cmocka_unit_test(test_tab_at_boundary),
        cmocka_unit_test(test_multiple_tabs),
        cmocka_unit_test(test_mixed),
        cmocka_unit_test(test_custom_width_4),
        cmocka_unit_test(test_cr_resets_column),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
