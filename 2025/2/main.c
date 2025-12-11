#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>
#include <stdio.h>

const char input[] = {
#embed "input.txt"
};

size_t digits(size_t n) {
  return n >= 10 ? digits(n / 10) + 1 : 1;
}

bool invalid(size_t n) {
  size_t len = digits(n);

  if (len % 2 == 1) return false;

  char *s = malloc(len + 1);

  snprintf(s, len + 1, "%ld", n);

  bool ret = !memcmp(s, s + (len / 2), len / 2);

  free(s);

  return ret;
}

size_t check_range(size_t start, size_t end, bool (*invalid)(size_t)) {
  size_t count = 0;

  for (size_t i = start; i <= end; ++i) {
    if (invalid(i)) {
      count += i;
    }
  }

  return count;
}

size_t driver(bool (*invalid)(size_t)) {
  size_t count = 0;

  for (size_t i = 0; i < sizeof(input); ++i) {
    if (isdigit(input[i])) {
      size_t start = atol(input+i);
      char *sep = strchr(input + i, '-');
      size_t end = atol(sep + 1);

      count += check_range(start, end, invalid);

      i = strchrnul(sep, ',') - input;
    }
  }

  return count;
}



bool new_invalid(size_t n) {
  size_t len = digits(n);

  if (len == 1) return false;

  char *s = malloc(len + 1);

  snprintf(s, len + 1, "%zu", n);

  bool ret = false;

  for (size_t i = len; i >= 2; --i) {
    if (len % i == 0) {
      bool matching = true;

      for (size_t j = 1; j < i; ++j) {
        if (memcmp(s, s + (j * (len / i)), len / i)) matching = false;
      }

      if (matching) {
        ret = true;

        break;
      }
    }
  }

  free(s);

  return ret;
}



int main(void) {
  printf("part 1: %zu\n", driver(invalid));

  printf("part 2: %zu\n", driver(new_invalid));
}
