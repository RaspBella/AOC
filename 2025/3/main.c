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



size_t even_more_joltage(char *bank) {
  return 0;
}



int main(void) {
  // setup input
  for (size_t i = 0; i < sizeof(input); ++i) {
    if (input[i] == '\n') input[i] = '\0';
  }

  printf("part 1: %zu\n", driver(max_joltage));

  printf("part 2: %zu\n", driver(even_more_joltage));
}
