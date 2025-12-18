#include <string.h>
#include <stdio.h>

char input[] = {
#embed "input.txt"
};

#define CTOD(c) ((c) - '0')

size_t max_joltage(char *bank) {
  int max = 0;

  for (size_t i = 0; i < strlen(bank) - 1; ++i) {
    for (size_t j = 1; j < strlen(bank); ++j) {
      if (i < j) {
        int tens = CTOD(bank[i]);
        int ones = CTOD(bank[j]);

        int num = tens * 10 + ones;

        if (num > max) max = num;
      }
    }
  }

  return max;
}

size_t driver(size_t (*mj)(char*)) {
  size_t count = 0;

  char *p = input;

  while (p < input + sizeof(input)) {
    count += mj(p);

    p += strlen(p) + 1;
  }

  return count;
}



struct slice {
  char *s;
  size_t start;
  size_t end;
};

size_t power(size_t b, size_t e) {
  if (e == 0) return 1;

  return b * power(b, e - 1);
}

unsigned find_max_digit(struct slice *slice) {
  unsigned max = 0;

  for (size_t i = slice->start; i < slice->end; ++i) {
    unsigned digit = CTOD(slice->s[i]);

    if (digit > max) {
      max = digit;

      slice->start = i + 1;
    }
  }

  return max;
}

size_t even_more_joltage(char *bank) {
  size_t max = 0;

  struct slice slice = {
    .s = bank,
    .start = 0,
    .end = strlen(bank) - 11
  };

  for (int i = 11; i >= 0; --i) {
    unsigned max_digit = 0;

    max += find_max_digit(&slice) * power(10, i);

    slice.end++;
  }

  return max;
}



int main(void) {
  // setup input
  for (size_t i = 0; i < sizeof(input); ++i) {
    if (input[i] == '\n') input[i] = '\0';
  }

  printf("part 1: %zu\n", driver(max_joltage));

  printf("part 2: %zu\n", driver(even_more_joltage));
}
