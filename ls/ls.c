#include <stdbool.h>
#include <dirent.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NAME "ls"

void usage(char *name) {
  fprintf(stderr, "Usage; %s [OPTIONS]... [FILE]...\n", name);
}

int main(int argc, char **argv) {
  int opt;
  bool show_hidden = false;
  opterr = 0; /* Disables getopt printing errors, these will print with usage */
  while ((opt = getopt(argc, argv, "a")) != -1) {
    switch (opt) {
    case 'a':
      show_hidden = true;
    default:
      usage(NAME);
      exit(EXIT_FAILURE);
    }
  }

  struct dirent **namelist;
  int n;
  const char *path = (optind < argc) ? argv[optind] : ".";

  n = scandir(path, &namelist, NULL, alphasort);

  if (n == -1) {
    fprintf(stderr, "%s: %s: %s", NAME, path, strerror(errno));
    exit(EXIT_FAILURE);
  }

  for (int i = 0; i < n; i++) {
    if (!show_hidden && namelist[i]->d_name[0] == '.') {
      continue;
    }
    printf("%s\n", namelist[i]->d_name);
  }

  free(namelist);
  return 0;
}
