#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define CELL_COUNT 30000
#define MAX_CODE_SIZE 65536

uint8_t cells[CELL_COUNT] = {0};

int main(int argc, char *argv[]) {

  if (argc < 2) {
    fprintf(stderr, "Usage: %s <FILE>\n", argv[0]);
  }

  FILE *file = fopen(argv[1], "r");
  if (file == NULL) {
    fprintf(stderr, "can't open file\n");
  }

  char program[MAX_CODE_SIZE] = {0};
  int length = fread(program, 1, MAX_CODE_SIZE, file);

  int pc = 0;
  int ptr = 0;

  pc = 0;
  while (pc < length) {

    switch (program[pc]) {
    case '>':
      if (ptr == CELL_COUNT - 1) {
        fprintf(stderr, "Memory overflow");
        exit(1);
      }
      ptr++;
      break;
    case '<':
      if (ptr == 0) {
        fprintf(stderr, "Memory underflow");
        exit(1);
      }
      ptr--;
      break;
    case '+':
      cells[ptr]++;
      break;
    case '-':
      cells[ptr]--;
      break;
    case ',':
      cells[ptr] = getchar();
      break;
    case '.':
      putchar(cells[ptr]);
      break;
    case '[':
      if (cells[ptr] == 0) {
        int counter = 0;
        for (;;) {
          pc++;
          if (pc > length) {
            fprintf(stderr, "No matching closing bracket\n");
            exit(1);
          }
          if (program[pc] == '[') {
            counter++;
          } else if (program[pc] == ']') {
            if (counter == 0) {
              break;
            }
            --counter;
          }
        }
      }
      break;
    case ']':
      if (cells[ptr] != 0) {
        int counter = 0;
        for (;;) {
          pc--;
          if (pc < 0) {
            fprintf(stderr, "No matching opening bracket\n");
            exit(1);
          }
          if (program[pc] == '[') {
            if (counter == 0) {
              break;
            }
            counter--;
          } else if (program[pc] == ']') {
            counter++;
          }
        }
      }
      break;
    }

    pc++;
  }

  return 0;
}
