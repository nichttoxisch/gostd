#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GOSTD_IMPLEMENTATION
#include "gostd.h"

static int tests_run = 0;
static int tests_failed = 0;
static void ok(bool cond, const char* name) {
  tests_run++;
  printf("[TEST] %d: %s ... ", tests_run, name);
  if (!cond) {
    tests_failed++;
    printf("");
    fprintf(stderr, "\n[ERROR]: %s\n", name);
  } else {
    printf("ok\n");
  }
}

static void test_str_compare_and_index(void) {
  str_t a = STR("abc");
  str_t b = STR("abd");
  str_t c = STR("abc");
  ok(str_compare(a, b) < 0, "compare a < b");
  ok(str_compare(b, a) > 0, "compare b > a");
  ok(str_compare(a, c) == 0, "compare a == c");

  ok(str_index(a, STR("b")) == 1, "index 'b' in 'abc' == 1");
  ok(str_index(STR(""), STR("")) == 0, "index empty in empty == 0");
  ok(str_index(STR("a"), STR("aa")) == -1, "index longer substr == -1");
  ok(str_index_last(STR("ababa"), STR("ba")) == 3, "last index");
}

static void test_prefix_suffix_fold(void) {
  ok(str_has_prefix(STR("hello"), STR("he")), "has prefix");
  ok(!str_has_prefix(STR("hi"), STR("hello")), "no prefix");
  ok(str_has_suffix(STR("file.txt"), STR(".txt")), "has suffix");
  ok(str_equal_fold(STR("GoLang"), STR("golang")), "equal fold ignores case");
  ok(!str_equal_fold(STR("a"), STR("b")), "equal fold different");
}

static void test_trim_and_space(void) {
  str_t s = STR("  abc \n\t ");
  str_t trimmed = str_trim_space(s);
  ok(trimmed.len == 3 && str_compare(trimmed, STR("abc")) == 0, "trim space");

  str_t all_spaces = STR("   \n\t");
  ok(str_trim_space(all_spaces).len == 0, "trim -> empty");

  ok(str_trim_prefix(STR("hello"), STR("x")).len == 5, "trim_prefix no-op");
  ok(str_trim_suffix(STR("hello"), STR("x")).len == 5, "trim_suffix no-op");
}

static void test_replace_repeat_join(void) {
  arena_t a = {0};
  str_t s = STR("ab");
  str_t with = STR("-");
  str_t replaced = str_replace(&a, s, STR(""), with, -1);
  ok(replaced.len == 5 && str_to_cstr(&a, replaced) &&
         str_compare(replaced, slice("-a-b-", 5)) == 0,
     "replace empty substr");

  str_t r0 = str_repeat(&a, STR("x"), 0);
  ok(r0.len == 0, "repeat zero -> empty");
  str_t r3 = str_repeat(&a, STR("yz"), 3);
  ok(r3.len == 6, "repeat 3 copies len");

  str_t elems0[1];
  str_t j0 = str_join(&a, elems0, 0, STR(","));
  ok(j0.len == 0, "join zero elems -> empty");

  str_t one = STR("solo");
  str_t j1 = str_join(&a, &one, 1, STR(","));
  ok(j1.len == 4 && str_compare(j1, one) == 0, "join one elem -> the elem");

  str_t elems2[3] = {STR("a"), STR("b"), STR("c")};
  str_t j2 = str_join(&a, elems2, 3, STR("-"));
  ok(j2.len == 5, "join three elems len");
  arena_free(&a);
}

static void test_fields_split_lines(void) {
  da(str_t) f = str_fields(STR("  a  b\tc  "));
  ok(da_cnt(f) == 3 && str_compare(f[0], STR("a")) == 0 &&
         str_compare(f[2], STR("c")) == 0,
     "fields trims and splits");
  da_free(f);

  da(str_t) lines = str_lines(STR("one\ntwo\nthree"));
  ok(da_cnt(lines) == 2, "lines count sanity");
  da_free(lines);
}

static void test_str_builder_edgecases(void) {
  str_builder_t sb = {0, 0, NULL};

  ok(str_builder_write(&sb, STR("")) == 0, "builder write empty returns 0");

  for (int i = 0; i < 200; i++) {
    char ch = (char)('a' + (i % 26));
    str_builder_write_char(&sb, ch);
  }
  ok(sb.len == 200, "builder len after writes");

  str_t out = str_builder_to_str_alloc(&sb);
  ok(out.len == 200, "builder_to_str_alloc length");

  if (out.len > 0 && out.ptr != NULL) {
    STR_FREE(out.ptr);
  }
  STR_BUILDER_FREE(sb.ptr);
}

int main(void) {
  test_str_compare_and_index();
  test_prefix_suffix_fold();
  test_trim_and_space();
  test_replace_repeat_join();
  test_fields_split_lines();
  test_str_builder_edgecases();

  if (tests_failed == 0) {
    printf("ALL TESTS PASSED (%d)\n", tests_run);
    return 0;
  } else {
    printf("TESTS RUN: %d  FAILED: %d\n", tests_run, tests_failed);
    return 1;
  }
}
