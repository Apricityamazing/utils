#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define NAME "cat"

void out(int fn, char *fname, char buf[]) {
  for (;;) {
    ssize_t ret;
    if ((ret = read(fn, buf, sizeof(&buf))) > 0) {
      write(STDOUT_FILENO, buf, ret);
    } else {
      if (ret == 0)
        break;
      fprintf(stderr, "%s: %s: %s\n", NAME, fname, strerror(errno));
      exit(EXIT_FAILURE);
    }
  }
}

void usage(char *name) {
  fprintf(stderr, "Usage: %s [OPTIONS]... [FILE]...\n", name);
}

int main(int argc, char **argv) {
  int opt;

  while ((opt = getopt(argc, argv, "")) != -1) {
    switch (opt) {
    default: /* anything that isn't defined */
      usage(argv[0]);
      exit(EXIT_FAILURE);
    }
  }

  char buf[2048];
  if (argc == 1) {
    out(STDIN_FILENO, "stdin", buf);
  }

  for (int i = optind; i < argc; i++) {
    int fn;
    if ((fn = open(argv[i], O_RDONLY)) < 0) {
      if (strcmp("-", argv[i]) == 0) {
        fn = STDIN_FILENO;
      } else {
        fprintf(stderr, "%s: %s: %s\n", NAME, argv[optind], strerror(errno));
        exit(EXIT_FAILURE);
      }
      out(fn, argv[i], buf);
    }
  }
  return 0;
}
