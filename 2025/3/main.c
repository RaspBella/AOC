#include <string.h>
#include <stdio.h>

char input[] = {
#embed "input.txt"
};

int max_joltage(char *bank) {
  return 0;
}

size_t a(void) {
  for (size_t i = 0; i < sizeof(input); ++i) {
    if (input[i] == '\n') input[i] = '\0';
  }

  size_t count = 0;

  char *p = input;

  while (p < input + sizeof(input)) {
    count += max_joltage(p);

    p += strlen(p) + 1;
  }

  return count;
}

int main(void) {
  printf("part 1: %zu\n", a());
}
