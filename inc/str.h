#ifndef STR_H_
#define STR_H_

#ifndef STR_BUILDER_MALLOC
#include <stdlib.h>
#define STR_BUILDER_MALLOC STR_MALLOC
#define STR_BUILDER_FREE free
#endif

#ifndef STR_MALLOC
#include <stdlib.h>
#define STR_MALLOC malloc
#define STR_FREE free
#endif

typedef char* cstr_t;

int cstr_len(cstr_t s);

typedef struct {
  int len;
  char* ptr;
} str_t;

#define STR_NULL (str_t){.ptr = NULL, .len = 0}
#define STR_EMPTY (str_t){.ptr = "", .len = 0}

#define str(s0) \
  (str_t) { .ptr = s0, .len = cstr_len(s0) }
#define STR(s0) (str_t){.ptr = s0, .len = sizeof(s0) - 1}

#define slice(pointer, length) \
  (str_t) { .len = (length), .ptr = (pointer) }

// Compare returns an integer comparing two strings lexicographically. The
// result will be 0 if a == b, -1 if a < b, and +1 if a > b.
int str_compare(str_t a, str_t b);

// Contains reports whether substr is within s.
bool str_contains(str_t s, str_t substr);

// ContainsAny reports whether any Unicode code points in chars are within s.
bool str_contains_any(str_t s, str_t chars);

// ContainsFunc reports whether any Unicode code points r within s satisfy f(r).
bool str_contains_func(str_t s, bool (*f)(char));

// Count counts the number of non-overlapping instances of substr in s. If
// substr is an empty string, Count returns 1 + the number of Unicode code
// points in s.
int str_count(str_t s, str_t substr);

// Cut slices s around the first instance of sep, returning the text before and
// after sep. The found result reports whether sep appears in s. If sep does not
// appear in s, cut returns s, "", false.
bool str_cut(str_t s, str_t sep, str_t* out_before, str_t* out_after);

// CutPrefix returns s without the provided leading prefix string and reports
// whether it found the prefix. If s doesn't start with prefix, CutPrefix
// returns s, false. If prefix is the empty string, CutPrefix returns s, true.
bool str_cut_prefix(str_t s, str_t prefix, str_t* out_after);

// CutSuffix returns s without the provided ending suffix string and reports
// whether it found the suffix. If s doesn't end with suffix, CutSuffix returns
// s, false. If suffix is the empty string, CutSuffix returns s, true.
bool str_cut_suffix(str_t s, str_t suffix, str_t* out_before);

// EqualFold reports whether s and t, interpreted as UTF-8 strings, are equal
// under simple Unicode case-folding, which is a more general form of
// case-insensitivity.
bool str_equal_fold(str_t s, str_t t);

// HasPrefix reports whether the string s begins with prefix.
bool str_has_prefix(str_t s, str_t prefix);

// HasSuffix reports whether the string s ends with suffix.
bool str_has_suffix(str_t s, str_t suffix);

// Index returns the index of the first instance of substr in s, or -1 if substr
// is not present in s.
int str_index(str_t s, str_t substr);

// IndexAny returns the index of the first instance of any Unicode code point
// from chars in s, or -1 if no Unicode code point from chars is present in s.
int str_index_any(str_t s, str_t chars);

// IndexByte returns the index of the first instance of c in s, or -1 if c is
// not present in s.
int str_index_char(str_t s, char ch);

// IndexFunc returns the index into s of the first Unicode code point satisfying
// f(c), or -1 if none do.
int str_index_func(str_t s, bool (*f)(char));

// LastIndex returns the index of the last instance of substr in s, or -1 if
// substr is not present in s.
int str_index_last(str_t s, str_t substr);

// LastIndexAny returns the index of the last instance of any Unicode code point
// from chars in s, or -1 if no Unicode code point from chars is present in s.
int str_index_last_any(str_t s, str_t chars);

// LastIndexByte returns the index of the last instance of c in s, or -1 if c is
// not present in s.
int str_index_last_char(str_t s, char ch);

// LastIndexFunc returns the index into s of the last Unicode code point
// satisfying f(c), or -1 if none do.
int str_index_last_func(str_t s, bool (*f)(char));

// ToUpper returns s with all Unicode letters mapped to their upper case.
str_t str_to_upper(arena_t* a, str_t s);

// Trim returns a slice of the string s with all leading and trailing Unicode
// code points contained in cutset removed.
str_t str_trim(str_t s, str_t cutset);

// TrimFunc returns a slice of the string s with all leading and trailing
// Unicode code points c satisfying f(c) removed.
str_t str_trim_func(str_t str_t, bool (*f)(char));

// TrimLeft returns a slice of the string s with all leading Unicode code points
// contained in cutset removed. To remove a prefix, use TrimPrefix instead.
str_t str_trim_left(str_t s, str_t cutset);

// TrimLeftFunc returns a slice of the string s with all leading Unicode code
// points c satisfying f(c) removed.
str_t str_trim_left_func(str_t s, bool (*f)(char));

// TrimPrefix returns s without the provided leading prefix string. If s doesn't
// start with prefix, s is returned unchanged.
str_t str_trim_prefix(str_t s, str_t prefix);

// TrimRight returns a slice of the string s, with all trailing Unicode code
// points contained in cutset removed. To remove a suffix, use TrimSuffix
// instead.
str_t str_trim_right(str_t s, str_t cutset);

// TrimRightFunc returns a slice of the string s with all trailing Unicode code
// points c satisfying f(c) removed.
str_t str_trim_right_func(str_t s, bool (*f)(char));

// TrimSpace returns a slice of the string s, with all leading and trailing
// white space removed, as defined by Unicode.
str_t str_trim_space(str_t s);

// TrimSuffix returns s without the provided trailing suffix string. If s
// doesn't end with suffix, s is returned unchanged.
str_t str_trim_suffix(str_t s, str_t suffix);

#ifndef STR_DISSABLE_STR_BUILDER
typedef struct {
  int cap;
  int len;
  char* ptr;
} str_builder_t;

// Grow grows b's capacity, if necessary, to guarantee space for another n
// bytes. After Grow(n), at least n bytes can be written to b without another
// allocation. If n is negative, Grow panics.
void str_builder_grow(str_builder_t* sb, int n);

// Reset resets the Builder to be empty.
void str_builder_reset(str_builder_t* sb);

// Write appends the contents of p to b's buffer. Write always returns len(p),
// nil.
int str_builder_write(str_builder_t* sb, str_t str);

// WriteByte appends the byte c to b's buffer. The returned error is always nil.
void str_builder_write_char(str_builder_t* sb, char ch);

#ifndef STR_DISSABLE_ARENA
str_t str_builder_to_str(const str_builder_t* sb, arena_t* a);
#endif  // STR_DISSABLE_ARENA

#ifndef STR_DISSABLE_ALLOC
str_t str_builder_to_str_alloc(const str_builder_t* sb);
#endif  // STR_DISSABLE_ALLOC

#endif  //  STR_DISSABLE_STR_BUILDER

#ifndef STR_DISSABLE_ARENA
#include "arena.h"

// ToCStr returns a NUL-terminated C string version of s.
cstr_t str_to_cstr(arena_t* a, str_t s);

// Clone returns a fresh copy of s. It guarantees to make a copy of s into a new
// allocation, which can be important when retaining only a small substring of a
// much larger string. Using Clone can help such programs use less memory. Of
// course, since using Clone makes a copy, overuse of Clone can make programs
// use more memory. Clone should typically be used only rarely, and only when
// profiling indicates that it is needed. For strings of length zero the string
// "" will be returned and no allocation is made.
str_t str_clone(arena_t* a, str_t s);

// Join concatenates the elements of its first argument to create a single
// string. The separator string sep is placed between elements in the resulting
// string.
str_t str_join(arena_t* a, str_t* elems, int elems_count, str_t sep);

// Map returns a copy of the string s with all its characters modified according
// to the mapping function. If mapping returns a negative value, the character
// is dropped from the string with no replacement.
str_t str_map(arena_t* a, str_t s, char (*f)(char));

// ToLower returns s with all Unicode letters mapped to their lower case.
str_t str_to_lower(arena_t* a, str_t s);

// Repeat returns a new string consisting of count copies of the string s.
// It panics if count is negative or if the result of (len(s) * count)
// overflows.
str_t str_repeat(arena_t* a, str_t s, int count);

// Replace returns a copy of the string s with the first n non-overlapping
// instances of old replaced by new. If old is empty, it matches at the
// beginning of the string and after each UTF-8 sequence, yielding up to k+1
// replacements for a k-rune string. If n < 0, there is no limit on the number
// of replacements.
str_t str_replace(arena_t* a, str_t s, str_t substr, str_t with, int n);

// ReplaceAll returns a copy of the string s with all non-overlapping instances
// of old replaced by new. If old is empty, it matches at the beginning of the
// string and after each UTF-8 sequence, yielding up to k+1 replacements for a
// k-rune string.
str_t str_replace_all(arena_t* a, str_t s, str_t substr, str_t with);

#endif  // STR_DISSABLE_ARENA

#ifndef STR_DISSABLE_ALLOC

// ToCStr returns a NUL-terminated C string version of s.
cstr_t str_to_cstr_alloc(str_t s);

// Clone returns a fresh copy of s. It guarantees to make a copy of s into a new
// allocation, which can be important when retaining only a small substring of a
// much larger string. Using Clone can help such programs use less memory. Of
// course, since using Clone makes a copy, overuse of Clone can make programs
// use more memory. Clone should typically be used only rarely, and only when
// profiling indicates that it is needed. For strings of length zero the string
// "" will be returned and no allocation is made.
str_t str_clone_alloc(str_t s);

// Frees an string that was allocated with the _alloc  function prefix
void str_free(str_t s);

// Fields splits the string s around each instance of one or more consecutive
// white space characters, as defined by unicode.IsSpace, returning a slice of
// substrings of s or an empty slice if s contains only white space. Every
// element of the returned slice is non-empty. Unlike Split, leading and
// trailing runs runs of white space characters are discarded.
da(str_t) str_fields(str_t s);

// FieldsFunc splits the string s at each run of Unicode code points c
// satisfying f(c) and returns an array of slices of s. If all code points in s
// satisfy f(c) or the string is empty, an empty slice is returned. Every
// element of the returned slice is non-empty. Unlike [SplitFunc], leading and
// trailing runs of code points satisfying f(c) are discarded.
da(str_t) str_fields_func(str_t s, bool (*f)(char));

// Lines returns an iterator over the newline-terminated lines in the string s.
// The lines yielded by the iterator include their terminating newlines. If s is
// empty, the iterator yields no lines at all. If s does not end in a newline,
// the final yielded line will not end in a newline. It returns a single-use
// iterator.
da(str_t) str_lines(str_t s);

// Map returns a copy of the string s with all its characters modified according
// to the mapping function. If mapping returns a negative value, the character
// is dropped from the string with no replacement.
str_t str_map_alloc(str_t s, char (*f)(char));

// ToLower returns s with all Unicode letters mapped to their lower case.
str_t str_to_lower_alloc(str_t s);

// Split slices s into all substrings separated by sep and returns a slice of
// the substrings between those separators. If s does not contain sep and sep is
// not empty, Split returns a slice of length 1 whose only element is s. If sep
// is empty, Split splits after each UTF-8 sequence. If both s and sep are
// empty, Split returns an empty slice. It is equivalent to SplitN with a count
// of -1.
da(str_t) str_split(str_t s, str_t sep);

// SplitAfter slices s into all substrings after each instance of sep and
// returns a slice of those substrings. If s does not contain sep and sep is not
// empty, SplitAfter returns a slice of length 1 whose only element is s. If sep
// is empty, SplitAfter splits after each UTF-8 sequence. If both s and sep are
// empty, SplitAfter returns an empty slice. It is equivalent to SplitAfterN
// with a count of -1.
da(str_t) str_split_after(str_t s, str_t sep);

// SplitAfterN slices s into substrings after each instance of sep and returns a
// slice of those substrings.
// The count determines the number of substrings to return:
// n > 0: at most n substrings; the last substring will be the unsplit
// remainder;
// n == 0: the result is nil (zero substrings);
// n < 0: all substrings.
da(str_t) str_split_after_n(str_t s, str_t sep, int n);

// SplitN slices s into substrings separated by sep and returns a slice of the
// substrings between those separators.
// The count determines the number of substrings to return:
// n > 0: at most n substrings; the last substring will be the unsplit
// remainder; n == 0: the result is nil (zero substrings); n < 0: all
// substrings. Edge cases for s and sep (for example, empty strings) are handled
// as described in the documentation for Split.
// To split around the first instance of a separator, see Cut.
da(str_t) str_split_n(str_t s, str_t sep, int n);

// Repeat returns a new string consisting of count copies of the string s.
// It panics if count is negative or if the result of (len(s) * count)
// overflows.
str_t str_repeat_alloc(str_t s, int count);

// Replace returns a copy of the string s with the first n non-overlapping
// instances of old replaced by new. If old is empty, it matches at the
// beginning of the string and after each UTF-8 sequence, yielding up to k+1
// replacements for a k-rune string. If n < 0, there is no limit on the number
// of replacements.
str_t str_replace_alloc(str_t s, str_t substr, str_t with, int n);

// ReplaceAll returns a copy of the string s with all non-overlapping instances
// of old replaced by new. If old is empty, it matches at the beginning of the
// string and after each UTF-8 sequence, yielding up to k+1 replacements for a
// k-rune string.
str_t str_replace_all_alloc(str_t s, str_t substr, str_t with);

// Join concatenates the elements of its first argument to create a single
// string. The separator string sep is placed between elements in the resulting
// string.
str_t str_join_alloc(str_t* elems, int elems_count, str_t sep);

// // String returns the accumulated string.
str_t str_builder_to_str_alloc(const str_builder_t* sb);
#endif  // STR_DISSABLE_ALLOC

#ifndef STR_DISSABLE_TEMP
#include "temp.h"

// ToCStr returns a NUL-terminated C string version of s.
cstr_t str_to_cstr_temp(str_t s);

// Clone returns a fresh copy of s. It guarantees to make a copy of s into a new
// allocation, which can be important when retaining only a small substring of a
// much larger string. Using Clone can help such programs use less memory. Of
// course, since using Clone makes a copy, overuse of Clone can make programs
// use more memory. Clone should typically be used only rarely, and only when
// profiling indicates that it is needed. For strings of length zero the string
// "" will be returned and no allocation is made.
str_t str_clone_temp(str_t s);

// Join concatenates the elements of its first argument to create a single
// string. The separator string sep is placed between elements in the resulting
// string.
str_t str_join_temp(str_t* elems, int elems_count, str_t sep);

// Map returns a copy of the string s with all its characters modified according
// to the mapping function. If mapping returns a negative value, the character
// is dropped from the string with no replacement.
str_t str_map_temp(str_t s, char (*f)(char));

// ToLower returns s with all Unicode letters mapped to their lower case.
str_t str_to_lower_temp(str_t s);

// Repeat returns a new string consisting of count copies of the string s.
// It panics if count is negative or if the result of (len(s) * count)
// overflows.
str_t str_repeat_temp(str_t s, int count);

// Replace returns a copy of the string s with the first n non-overlapping
// instances of old replaced by new. If old is empty, it matches at the
// beginning of the string and after each UTF-8 sequence, yielding up to k+1
// replacements for a k-rune string. If n < 0, there is no limit on the number
// of replacements.
str_t str_replace_temp(str_t s, str_t substr, str_t with, int n);

// ReplaceAll returns a copy of the string s with all non-overlapping instances
// of old replaced by new. If old is empty, it matches at the beginning of the
// string and after each UTF-8 sequence, yielding up to k+1 replacements for a
// k-rune string.
str_t str_replace_all_temp(str_t s, str_t substr, str_t with);

// String returns the accumulated string.
str_t str_builder_to_str_temp(const str_builder_t* sb);
#endif  // STR_NO_TEMP

#endif  // STR_H_

#ifdef STR_IMPLEMENTATION

int str_compare(str_t a, str_t b) {
  int min_len = a.len < b.len ? a.len : b.len;
  for (int i = 0; i < min_len; i++) {
    if (a.ptr[i] != b.ptr[i]) {
      return (unsigned char)a.ptr[i] < (unsigned char)b.ptr[i] ? -1 : 1;
    }
  }
  if (a.len == b.len) return 0;
  return a.len < b.len ? -1 : 1;
}

bool str_contains(str_t s, str_t substr) { return str_index(s, substr) != -1; }

bool str_contains_any(str_t s, str_t chars) {
  return str_index_any(s, chars) != -1;
}

bool str_contains_func(str_t s, bool (*f)(char)) {
  return str_index_func(s, f) != -1;
}

int str_count(str_t s, str_t substr) {
  if (substr.len == 0) return s.len + 1;
  int count = 0;
  int index = 0;
  while ((index = str_index(slice(s.ptr + index, s.len - index), substr)) !=
         -1) {
    count++;
    index += substr.len;
  }
  return count;
}

bool str_cut(str_t s, str_t sep, str_t* out_before, str_t* out_after) {
  int index = str_index(s, sep);
  if (index == -1) {
    *out_before = s;
    *out_after = slice("", 0);
    return false;
  }
  *out_before = slice(s.ptr, index);
  *out_after = slice(s.ptr + index + sep.len, s.len - index - sep.len);
  return true;
}

bool str_cut_prefix(str_t s, str_t prefix, str_t* out_after) {
  if (str_has_prefix(s, prefix)) {
    *out_after = slice(s.ptr + prefix.len, s.len - prefix.len);
    return true;
  }
  *out_after = s;
  return false;
}

bool str_cut_suffix(str_t s, str_t suffix, str_t* out_before) {
  if (str_has_suffix(s, suffix)) {
    *out_before = slice(s.ptr, s.len - suffix.len);
    return true;
  }
  *out_before = s;
  return false;
}

char char_to_upper(char ch) {
  if (ch >= 'a' && ch <= 'z') return ch - ('a' - 'A');
  return ch;
}

char char_to_lower(char ch) {
  if (ch >= 'A' && ch <= 'Z') return ch + ('a' - 'A');
  return ch;
}

bool str_equal_fold(str_t s, str_t t) {
  if (s.len != t.len) return false;
  for (int i = 0; i < s.len; i++) {
    char a = char_to_upper(s.ptr[i]);
    char b = char_to_upper(t.ptr[i]);
    if (a != b) {
      return false;
    }
  }
  return true;
}

bool str_has_prefix(str_t s, str_t prefix) {
  if (s.len < prefix.len) return false;
  for (int i = 0; i < prefix.len; i++) {
    if (s.ptr[i] != prefix.ptr[i]) {
      return false;
    }
  }
  return true;
}

bool str_has_suffix(str_t s, str_t suffix) {
  if (s.len < suffix.len) return false;
  for (int i = 0; i < suffix.len; i++) {
    if (s.ptr[s.len - suffix.len + i] != suffix.ptr[i]) {
      return false;
    }
  }
  return true;
}

int str_index(str_t s, str_t substr) {
  if (substr.len == 0) return 0;
  if (substr.len > s.len) return -1;
  for (int i = 0; i <= s.len - substr.len; i++) {
    if (str_compare(slice(s.ptr + i, substr.len), substr) == 0) {
      return i;
    }
  }
  return -1;
}

int str_index_any(str_t s, str_t chars) {
  for (int i = 0; i < s.len; i++) {
    for (int j = 0; j < chars.len; j++) {
      if (s.ptr[i] == chars.ptr[j]) {
        return i;
      }
    }
  }
  return -1;
}

int str_index_char(str_t s, char ch) {
  for (int i = 0; i < s.len; i++) {
    if (s.ptr[i] == ch) {
      return i;
    }
  }
  return -1;
}

int str_index_func(str_t s, bool (*f)(char)) {
  for (int i = 0; i < s.len; i++) {
    if (f(s.ptr[i])) {
      return i;
    }
  }
  return -1;
}

int str_index_last(str_t s, str_t substr) {
  if (substr.len == 0) return s.len;
  if (substr.len > s.len) return -1;
  for (int i = s.len - substr.len; i >= 0; i--) {
    if (str_compare(slice(s.ptr + i, substr.len), substr) == 0) {
      return i;
    }
  }
  return -1;
}

int str_index_last_any(str_t s, str_t chars) {
  for (int i = s.len - 1; i >= 0; i--) {
    for (int j = 0; j < chars.len; j++) {
      if (s.ptr[i] == chars.ptr[j]) {
        return i;
      }
    }
  }
  return -1;
}

int str_index_last_char(str_t s, char ch) {
  for (int i = s.len - 1; i >= 0; i--) {
    if (s.ptr[i] == ch) {
      return i;
    }
  }
  return -1;
}

int str_index_last_func(str_t s, bool (*f)(char)) {
  for (int i = s.len - 1; i >= 0; i--) {
    if (f(s.ptr[i])) {
      return i;
    }
  }
  return -1;
}

str_t str_trim(str_t s, str_t cutset) {
  s = str_trim_left(s, cutset);
  s = str_trim_right(s, cutset);
  return s;
}

str_t str_trim_func(str_t s, bool (*f)(char)) {
  s = str_trim_left_func(s, f);
  s = str_trim_right_func(s, f);
  return s;
}

str_t str_trim_left(str_t s, str_t cutset) {
  int start = 0;

  while (start < s.len) {
    if (str_contains_any(slice(cutset.ptr, cutset.len),
                         slice(&s.ptr[start], 1))) {
      start += 1;
    } else {
      break;
    }
  }

  return slice(s.ptr + start, s.len - start);
}

str_t str_trim_left_func(str_t s, bool (*f)(char)) {
  int start = 0;

  while (start < s.len) {
    if (f(s.ptr[start])) {
      start += 1;
    } else {
      break;
    }
  }

  return slice(s.ptr + start, s.len - start);
}

str_t str_trim_prefix(str_t s, str_t prefix) {
  if (str_has_prefix(s, prefix)) {
    return slice(s.ptr + prefix.len, s.len - prefix.len);
  }
  return s;
}

str_t str_trim_right(str_t s, str_t cutset) {
  int end = s.len - 1;

  while (end >= 0) {
    if (str_contains_any(slice(cutset.ptr, cutset.len),
                         slice(&s.ptr[end], 1))) {
      end -= 1;
    } else {
      break;
    }
  }

  return slice(s.ptr, end + 1);
}

str_t str_trim_right_func(str_t s, bool (*f)(char)) {
  int end = s.len - 1;

  while (end >= 0) {
    if (f(s.ptr[end])) {
      end -= 1;
    } else {
      break;
    }
  }

  return slice(s.ptr, end + 1);
}

bool char_is_space(char ch) {
  return ch == ' ' || ch == '\n' || ch == '\t' || ch == '\r' || ch == '\v' ||
         ch == '\f';
}

bool char_is_not_space(char ch) { return !char_is_space(ch); }

str_t str_trim_space(str_t s) {
  s = str_trim_func(s, char_is_space);
  return s;
}

str_t str_trim_suffix(str_t s, str_t suffix) {
  if (str_has_suffix(s, suffix)) {
    return slice(s.ptr, s.len - suffix.len);
  }
  return s;
}

#ifndef STR_DISSABLE_ARENA
#include "arena.h"

cstr_t str_to_cstr(arena_t* a, str_t s) {
  char* out = arena_alloc(a, s.len + 1);
  mem_copy(out, s.ptr, s.len);
  out[s.len] = '\0';
  return out;
}

str_t str_clone(arena_t* a, str_t s) {
  if (s.len == 0) {
    return STR_EMPTY;
  }
  char* out = arena_alloc(a, s.len);
  mem_copy(out, s.ptr, s.len);
  return slice(out, s.len);
}

str_t str_repeat(arena_t* a, str_t s, int count) {
  if (s.len == 0 || count == 0) return STR_EMPTY;

  size_t total_len = (size_t)s.len * (size_t)count;
  char* out = arena_alloc(a, (int)total_len);
  for (int i = 0; i < count; i++) {
    mem_copy(out + i * s.len, s.ptr, s.len);
  }
  return slice(out, (int)total_len);
}

str_t str_replace(arena_t* a, str_t s, str_t substr, str_t with, int n) {
  if (substr.len == 0) {
    // Special case: insert 'with' between each character and at the ends.
    int new_len = s.len + (s.len + 1) * with.len;
    char* out = arena_alloc(a, new_len);
    int pos = 0;
    for (int i = 0; i < s.len; i++) {
      mem_copy(out + pos, with.ptr, with.len);
      pos += with.len;
      out[pos] = s.ptr[i];
      pos += 1;
    }
    mem_copy(out + pos, with.ptr, with.len);
    return slice(out, new_len);
  }

  int count = str_count(s, substr);
  int new_len = s.len + count * (with.len - substr.len);
  char* out = arena_alloc(a, new_len);

  int src_pos = 0;
  int dest_pos = 0;
  int replaced = 0;
  while (src_pos < s.len) {
    int match_index =
        str_index(slice(s.ptr + src_pos, s.len - src_pos), substr);
    if (match_index == -1 || (n >= 0 && replaced >= n)) {
      mem_copy(out + dest_pos, s.ptr + src_pos, s.len - src_pos);
      dest_pos += s.len - src_pos;
      break;
    }
    mem_copy(out + dest_pos, s.ptr + src_pos, match_index);
    dest_pos += match_index;
    mem_copy(out + dest_pos, with.ptr, with.len);
    dest_pos += with.len;
    src_pos += match_index + substr.len;
    replaced++;
  }

  return slice(out, new_len);
}

str_t str_replace_all(arena_t* a, str_t s, str_t substr, str_t with) {
  return str_replace(a, s, substr, with, -1);
}
str_t str_join(arena_t* a, str_t* elems, int elems_count, str_t sep) {
  if (elems_count == 0) return STR_EMPTY;
  if (elems_count == 1) return str_clone(a, elems[0]);

  int total_len = 0;
  for (int i = 0; i < elems_count; i++) {
    total_len += elems[i].len;
    if (i < elems_count - 1) {
      total_len += sep.len;
    }
  }

  char* out = arena_alloc(a, total_len);
  int pos = 0;
  for (int i = 0; i < elems_count; i++) {
    mem_copy(out + pos, elems[i].ptr, elems[i].len);
    pos += elems[i].len;
    if (i < elems_count - 1) {
      mem_copy(out + pos, sep.ptr, sep.len);
      pos += sep.len;
    }
  }

  return slice(out, total_len);
}

str_t str_map(arena_t* a, str_t s, char (*f)(char)) {
  char* out = arena_alloc(a, s.len);
  for (int i = 0; i < s.len; i++) {
    char mapped = f(s.ptr[i]);
    out[i] = (char)mapped;
  }
  return slice(out, s.len);
}

str_t str_to_lower(arena_t* a, str_t s) { return str_map(a, s, char_to_lower); }

str_t str_to_upper(arena_t* a, str_t s) { return str_map(a, s, char_to_upper); }

str_t str_builder_to_str(const str_builder_t* sb, arena_t* a) {
  char* out = arena_alloc(a, sb->len);
  mem_copy(out, sb->ptr, sb->len);
  return slice(out, sb->len);
}

#endif  // STR_DISSABLE_ARENA

#ifndef STR_DISSABLE_ALLOC

cstr_t str_to_cstr_alloc(str_t s) {
  char* out = STR_MALLOC(s.len + 1);
  mem_copy(out, s.ptr, s.len);
  out[s.len] = '\0';
  return out;
}

str_t str_clone_alloc(str_t s) {
  if (s.len == 0) return STR_EMPTY;
  char* out = STR_MALLOC(s.len);
  mem_copy(out, s.ptr, s.len);
  return slice(out, s.len);
}

da(str_t) str_fields(str_t s) {
  da(str_t) result = NULL;
  while (true) {
    s = str_trim_left_func(s, char_is_space);
    if (s.len == 0) break;
    char* start = s.ptr;
    int start_len = s.len;
    s = str_trim_left_func(s, char_is_not_space);
    da_append(&result, slice(start, start_len - s.len));
  }
  return result;
}

da(str_t) str_fields_func(str_t s, bool (*f)(char)) {
  da(str_t) result = NULL;
  while (true) {
    s = str_trim_left_func(s, f);
    if (s.len == 0) break;
    char* start = s.ptr;
    int start_len = s.len;
    while (s.len > 0 && !f(s.ptr[0])) {
      s = slice(s.ptr + 1, s.len - 1);
    }
    da_append(&result, slice(start, start_len - s.len));
  }
  return result;
}

da(str_t) str_split(str_t s, str_t sep) { return str_split_n(s, sep, -1); }

da(str_t) str_split_after(str_t s, str_t sep) {
  return str_split_after_n(s, sep, -1);
}

da(str_t) str_split_after_n(str_t s, str_t sep, int n) {
  da(str_t) result = NULL;
  if (sep.len == 0) {
    for (int i = 0; i < s.len; i++) {
      if (n >= 0 && da_cnt(result) >= n - 1) break;
      da_append(&result, slice(s.ptr + i, 1));
    }
    if (n < 0 || da_cnt(result) < n) {
      da_append(&result, slice(s.ptr + da_cnt(result), s.len - da_cnt(result)));
    }
    return result;
  }

  int index = 0;
  while (index <= s.len) {
    if (n >= 0 && da_cnt(result) >= n - 1) break;
    int match_index = str_index(slice(s.ptr + index, s.len - index), sep);
    if (match_index == -1) break;
    da_append(&result, slice(s.ptr + index, match_index + sep.len));
    index += match_index + sep.len;
  }
  da_append(&result, slice(s.ptr + index, s.len - index));
  return result;
}

da(str_t) str_split_n(str_t s, str_t sep, int n) {
  da(str_t) result = NULL;
  if (sep.len == 0) {
    for (int i = 0; i < s.len; i++) {
      if (n >= 0 && da_cnt(result) >= n - 1) break;
      da_append(&result, slice(s.ptr + i, 1));
    }
    if (n < 0 || da_cnt(result) < n) {
      da_append(&result, slice(s.ptr + da_cnt(result), s.len - da_cnt(result)));
    }
    return result;
  }

  int index = 0;
  while (index <= s.len) {
    if (n >= 0 && da_cnt(result) >= n - 1) break;
    int match_index = str_index(slice(s.ptr + index, s.len - index), sep);
    if (match_index == -1) break;
    da_append(&result, slice(s.ptr + index, match_index));
    index += match_index + sep.len;
  }
  da_append(&result, slice(s.ptr + index, s.len - index));
  return result;
}

da(str_t) str_lines(str_t s) {
  da(str_t) result = NULL;

  str_t line;
  while (str_cut(s, slice("\n", 1), &line, &s)) {
    da_append(&result, line);
  }
  return result;
}

str_t str_map_alloc(str_t s, char (*f)(char)) {
  char* out = STR_MALLOC(s.len);
  for (int i = 0; i < s.len; i++) {
    char mapped = f(s.ptr[i]);
    out[i] = (char)mapped;
  }
  return slice(out, s.len);
}

str_t str_to_lower_alloc(str_t s) { return str_map_alloc(s, char_to_lower); }
str_t str_to_upper_alloc(str_t s) { return str_map_alloc(s, char_to_upper); }
str_t str_repeat_alloc(str_t s, int count) {
  if (s.len == 0 || count == 0) return STR_EMPTY;

  size_t total_len = (size_t)s.len * (size_t)count;
  char* out = STR_MALLOC((size_t)total_len);
  for (int i = 0; i < count; i++) {
    mem_copy(out + i * s.len, s.ptr, s.len);
  }
  return slice(out, (int)total_len);
}

str_t str_replace_alloc(str_t s, str_t substr, str_t with, int n) {
  if (substr.len == 0) {
    int new_len = s.len + (s.len + 1) * with.len;
    char* out = STR_MALLOC(new_len);
    int pos = 0;
    for (int i = 0; i < s.len; i++) {
      mem_copy(out + pos, with.ptr, with.len);
      pos += with.len;
      out[pos] = s.ptr[i];
      pos += 1;
    }
    mem_copy(out + pos, with.ptr, with.len);
    return slice(out, new_len);
  }

  int count = str_count(s, substr);
  int new_len = s.len + count * (with.len - substr.len);
  char* out = STR_MALLOC(new_len);

  int src_pos = 0;
  int dest_pos = 0;
  int replaced = 0;
  while (src_pos < s.len) {
    int match_index =
        str_index(slice(s.ptr + src_pos, s.len - src_pos), substr);
    if (match_index == -1 || (n >= 0 && replaced >= n)) {
      mem_copy(out + dest_pos, s.ptr + src_pos, s.len - src_pos);
      dest_pos += s.len - src_pos;
      break;
    }
    mem_copy(out + dest_pos, s.ptr + src_pos, match_index);
    dest_pos += match_index;
    mem_copy(out + dest_pos, with.ptr, with.len);
    dest_pos += with.len;
    src_pos += match_index + substr.len;
    replaced++;
  }

  return slice(out, new_len);
}

str_t str_replace_all_alloc(str_t s, str_t substr, str_t with) {
  return str_replace_alloc(s, substr, with, -1);
}

str_t str_join_alloc(str_t* elems, int elems_count, str_t sep) {
  if (elems_count == 0) return STR_EMPTY;
  if (elems_count == 1) return str_clone_alloc(elems[0]);

  int total_len = 0;
  for (int i = 0; i < elems_count; i++) {
    total_len += elems[i].len;
    if (i < elems_count - 1) {
      total_len += sep.len;
    }
  }

  char* out = STR_MALLOC(total_len);
  int pos = 0;
  for (int i = 0; i < elems_count; i++) {
    mem_copy(out + pos, elems[i].ptr, elems[i].len);
    pos += elems[i].len;
    if (i < elems_count - 1) {
      mem_copy(out + pos, sep.ptr, sep.len);
      pos += sep.len;
    }
  }

  return slice(out, total_len);
}

#endif  // STR_DISSABLE_ALLOC

#ifndef STR_DISSABLE_TEMP
#include "temp.h"
str_t str_clone_temp(str_t s) {
  if (s.len == 0) {
    return STR_EMPTY;
  }
  char* out = temp_alloc(s.len);
  mem_copy(out, s.ptr, s.len);
  return slice(out, s.len);
}
str_t str_join_temp(str_t* elems, int elems_count, str_t sep) {
  if (elems_count == 0) return STR_EMPTY;
  if (elems_count == 1) return str_clone_temp(elems[0]);

  int total_len = 0;
  for (int i = 0; i < elems_count; i++) {
    total_len += elems[i].len;
    if (i < elems_count - 1) {
      total_len += sep.len;
    }
  }

  char* out = temp_alloc(total_len);
  int pos = 0;
  for (int i = 0; i < elems_count; i++) {
    mem_copy(out + pos, elems[i].ptr, elems[i].len);
    pos += elems[i].len;
    if (i < elems_count - 1) {
      mem_copy(out + pos, sep.ptr, sep.len);
      pos += sep.len;
    }
  }

  return slice(out, total_len);
}

str_t str_map_temp(str_t s, char (*f)(char)) {
  char* out = temp_alloc(s.len);
  for (int i = 0; i < s.len; i++) {
    char mapped = f(s.ptr[i]);
    out[i] = (char)mapped;
  }
  return slice(out, s.len);
}

str_t str_to_lower_temp(str_t s) { return str_map_temp(s, char_to_lower); }

str_t str_to_upper_temp(str_t s) { return str_map_temp(s, char_to_upper); }

str_t str_repeat_temp(str_t s, int count) {
  if (s.len == 0 || count == 0) return STR_EMPTY;

  size_t total_len = (size_t)s.len * (size_t)count;
  char* out = temp_alloc((int)total_len);
  for (int i = 0; i < count; i++) {
    mem_copy(out + i * s.len, s.ptr, s.len);
  }
  return slice(out, (int)total_len);
}
str_t str_replace_temp(str_t s, str_t substr, str_t with, int n) {
  if (substr.len == 0) {
    int new_len = s.len + (s.len + 1) * with.len;
    char* out = temp_alloc(new_len);
    int pos = 0;
    for (int i = 0; i < s.len; i++) {
      mem_copy(out + pos, with.ptr, with.len);
      pos += with.len;
      out[pos] = s.ptr[i];
      pos += 1;
    }
    mem_copy(out + pos, with.ptr, with.len);
    return slice(out, new_len);
  }

  int count = str_count(s, substr);
  int new_len = s.len + count * (with.len - substr.len);
  char* out = temp_alloc(new_len);

  int src_pos = 0;
  int dest_pos = 0;
  int replaced = 0;
  while (src_pos < s.len) {
    int match_index =
        str_index(slice(s.ptr + src_pos, s.len - src_pos), substr);
    if (match_index == -1 || (n >= 0 && replaced >= n)) {
      mem_copy(out + dest_pos, s.ptr + src_pos, s.len - src_pos);
      dest_pos += s.len - src_pos;
      break;
    }
    mem_copy(out + dest_pos, s.ptr + src_pos, match_index);
    dest_pos += match_index;
    mem_copy(out + dest_pos, with.ptr, with.len);
    dest_pos += with.len;
    src_pos += match_index + substr.len;
    replaced++;
  }

  return slice(out, new_len);
}

str_t str_replace_all_temp(str_t s, str_t substr, str_t with) {
  return str_replace_temp(s, substr, with, -1);
}

str_t str_builder_to_str_temp(const str_builder_t* sb) {
  char* out = temp_alloc(sb->len);
  mem_copy(out, sb->ptr, sb->len);
  return slice(out, sb->len);
}

#endif  // STR_NO_TEMP

#ifndef STR_DISSABLE_STR_BUILDER

void str_builder_grow(str_builder_t* sb, int n) {
  if (sb->len + n <= sb->cap) return;

  int new_cap = sb->cap * 2;
  if (new_cap < sb->len + n) {
    new_cap = sb->len + n;
  }
  char* new_ptr = STR_BUILDER_MALLOC(new_cap);
  mem_copy(new_ptr, sb->ptr, sb->len);
  STR_BUILDER_FREE(sb->ptr);
  sb->ptr = new_ptr;
  sb->cap = new_cap;
}

void str_builder_reset(str_builder_t* sb) { sb->len = 0; }

int str_builder_write(str_builder_t* sb, str_t str) {
  str_builder_grow(sb, str.len);
  mem_copy(sb->ptr + sb->len, str.ptr, str.len);
  sb->len += str.len;
  return str.len;
}

void str_builder_write_char(str_builder_t* sb, char ch) {
  str_builder_grow(sb, 1);
  sb->ptr[sb->len] = ch;
  sb->len += 1;
}

#ifndef STR_DISSABLE_ALLOC
str_t str_builder_to_str_alloc(const str_builder_t* sb) {
  char* out = STR_MALLOC(sb->len);
  mem_copy(out, sb->ptr, sb->len);
  return slice(out, sb->len);
}
#endif  // STR_DISSABLE_ALLOC

#endif

#endif  // STR_IMPLEMENTATION
#undef STR_IMPLEMENTATION