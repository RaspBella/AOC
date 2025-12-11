#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdio.h>

const char input[] = {
#embed "input.txt"
};

int digits(int n) {
  static int count = 0;

  if (n > 0) {
    count += 1;
    digits(n / 10);
  }

  return count;
}

int a(void) {
  int count = 0;

  for (int i = 0; i < sizeof(input); ++i) {
    if (isdigit(input[i])) {
      long start = atol(input+i);
      char *sep = strchr(input + i, '-');
      long end = atol(sep + 1);

      i = strchrnul(sep, ',') - input;
    }
  }

  return count;
}

int main(void) {
  printf("part 1: %d\n", a());
}
