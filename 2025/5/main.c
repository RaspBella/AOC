#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

char input[] = {
#embed "input.txt"
};

struct range {
  size_t start;
  size_t end;
};

bool in_range(size_t x, struct range xs) {
  return x >= xs.start && x <= xs.end;
}

size_t range_count;

size_t offset;



size_t a(struct range ranges[range_count]) {
  size_t count = 0;

  for (char *i = input + offset; i < input + sizeof(input); i = strchr(i, '\n') + 1) {
    size_t x = atol(i);

    bool fresh = false;

    for (size_t i = 0; i < range_count; ++i) {
      if (in_range(x, ranges[i])) {
        fresh = true;

        break;
      }
    }

    if (fresh) count++;
  }

  return count;
}



int main(void) {
  // setup input

  for (size_t i = 0; i < sizeof(input); ++i) {
    if (input[i] == '-') range_count++;
  }

  struct range ranges[range_count];

  char *p = input;

  for (size_t i = 0; i < range_count; ++i) {
    ranges[i].start = atol(p);

    p = strchr(p, '-') + 1;

    ranges[i].end = atol(p);

    p = strchr(p, '\n') + 1;
  }

  offset = ++p - input;

  printf("part 1: %zu\n", a(ranges));
}
