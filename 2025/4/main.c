#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

char input[] = {
#embed "input.txt"
};

size_t rows;
size_t cols;

void init_grid(char grid[rows][cols]) {
  memset(grid, '#', rows * cols);

  size_t row = 0;
  size_t col = 0;

  for (size_t i = 0; i < sizeof(input); ++i) {
    if (input[i] == '\n') {
      row++;
      col = 0;
    }

    else {
      grid[row + 1][col + 1] = input[i];
      col++;
    }
  }
}

void print_grid(char grid[rows][cols]) {
  for (size_t i = 0; i < rows; ++i) {
    for (size_t j = 0; j < cols; ++j) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
}



size_t find_movable_rolls(char grid[rows][cols], bool remove) {
  size_t rolls = 0;

  for (size_t i = 1; i < rows - 1; ++i) {
    for (size_t j = 1; j < cols - 1; ++j) {
      if (grid[i][j] == '@') {
        unsigned count = 0;

        for (signed rel_i = -1; rel_i <= 1; ++rel_i) {
          for (signed rel_j = -1; rel_j <= 1; ++rel_j) {
            if (rel_i == 0 && rel_j == 0) continue;

            else if (grid[i + rel_i][j + rel_j] == '@') count++;
          }
        }

        if (count < 4) {
          rolls++;

          if (remove) grid[i][j] = '.';
        }
      }
    }
  }

  return rolls;
}



size_t a(char grid[rows][cols]) {
  return find_movable_rolls(grid, false);
}



size_t b(char grid[rows][cols]) {
  size_t total = 0;
  size_t count;

  while ((count = find_movable_rolls(grid, true))) {
    total += count;
  }

  return total;
}



int main(void) {
  // setup input
  for (size_t i = 0; i < sizeof(input); ++i) {
    if (input[i] == '\n') {
      rows++;
      if (cols == 0) cols = i;
    }
  }

  rows += 2;
  cols += 2;

  char grid[rows][cols];

  init_grid(grid);

  // print_grid(grid); // check grid is sane

  printf("part 1: %zu\n", a(grid));

  printf("part 2: %zu\n", b(grid));
}
