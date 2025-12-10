#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

const char input[] = {
#embed "input.txt"
};

int dial = 50;

void turn(int n) {
  dial += n;
  dial %= 100;
}

int a(void) {
  int count = 0;

  for (int i = 0; i < sizeof(input); ++i) {
    printf("%d: %c\n", input[i], input[i]);

    if (input[i] == 'L') {
      turn(-atoi(input+i+1));

      if (dial == 0) count++;
    }

    else if (input[i] == 'R') {
      turn(atoi(input+i+1));

      if (dial == 0) count++;
    }
  }

  return count;
}



enum DIRECTION {
  LEFT = 'L',
  RIGHT = 'R'
};

int slow_turn(int n, enum DIRECTION d) {
  int count = 0;

  for (int i = 0; i < n; ++i) {
    if (d == LEFT) turn(-1);

    else if (d == RIGHT) turn(1);

    if (dial == 0) count++;
  }

  return count;
}

int b(void) {
  int count = 0;

  for (int i = 0; i < sizeof(input); ++i) {
    if (input[i] == LEFT) {
      count += slow_turn(atoi(input+i+1), LEFT);
    }

    else if (input[i] == RIGHT) {
      count += slow_turn(atoi(input+i+1), RIGHT);
    }
  }

  return count;
}



int main(void) {
  printf("part 1 = %d\n", a());

  dial = 50;

  printf("part 2 = %d\n", b());
}
