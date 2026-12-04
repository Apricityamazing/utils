#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void usage(char *name) {
  fprintf(stderr, "Usage: %s [SOURCE FILE(S)]... [TARGET]", name);
}

int main(int argc, char **argv) {
  int opt;

  while ((opt = getopt(argc, argv, "")) != -1) {
    switch (opt) {
    default: /* any option that isn't defined */
      usage(argv[0]);
      exit(EXIT_FAILURE);
    }
  }

  return 0;
}
