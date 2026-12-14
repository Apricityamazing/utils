#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <grp.h>
#include <pwd.h>
#include <stdbool.h>
#include <stdcountof.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>

#define LONG_ERROR(file, i, n)                                                 \
  fprintf(stderr, "%s: %s: %s", NAME, strerror(errno), namelist[i]->d_name);   \
  for (int i = i; i < n; i++)                                                  \
    free(namelist[i]);                                                         \
  free(namelist);                                                              \
  exit(EXIT_FAILURE);

#define NAME "ls"

static int printlong(struct stat *stats) {
  char permissions[11];
  int mode = stats->st_mode;
  /* manual for the checks is at inode(7) OR stat(2) */
  if (S_ISDIR(mode))
    permissions[0] = 'd';
  else if (S_ISLNK(mode))
    permissions[0] = 'l';
  else if (S_ISCHR(mode))
    permissions[0] = 'c';
  else if (S_ISBLK(mode))
    permissions[0] = 'b';
  else if (S_ISFIFO(mode))
    permissions[0] = 'p';
  else if (S_ISSOCK(mode))
    permissions[0] = 's';
  else
    permissions[0] = '-';

  permissions[1] = (mode & S_IRUSR) ? 'r' : '-';
  permissions[2] = (mode & S_IWUSR) ? 'w' : '-';
  permissions[3] = (mode & S_IXUSR) ? 'x' : '-';
  permissions[4] = (mode & S_IRGRP) ? 'r' : '-';
  permissions[5] = (mode & S_IWGRP) ? 'w' : '-';
  permissions[6] = (mode & S_IXGRP) ? 'x' : '-';
  permissions[7] = (mode & S_IROTH) ? 'r' : '-';
  permissions[8] = (mode & S_IWOTH) ? 'w' : '-';
  permissions[9] = (mode & S_IXOTH) ? 'x' : '-';
  permissions[10] = '\0';

  struct passwd *pwd;
  char user[LOGIN_NAME_MAX];
  if ((pwd = getpwuid(stats->st_uid)) != NULL) {
    strcpy(user, pwd->pw_name);
  } else {
    /* At max uid_t can be 10 bytes long + null byte */
    snprintf(user, 11, "%d", stats->st_uid);
  }

  struct group *grp;
  char group[LOGIN_NAME_MAX];
  if ((grp = getgrgid(stats->st_gid)) != NULL) {
    strcpy(group, grp->gr_name);
  } else {
    /* Same idea as uid_t  for gid_t */
    snprintf(group, 11, "%d", stats->st_gid);
  }

  struct tm *tm_info = localtime(&stats->st_mtim.tv_sec);
  char mtime[1024]; /* 1 KiB just to not allow a buffer overflow using other
                       locales */
  strftime(mtime, sizeof(mtime), "%b %e %H:%M", tm_info);

  printf("%s %d %s %s %d %s ", permissions, (int)stats->st_nlink, user, group,
         (int)stats->st_size, mtime);
  return 0;
}

void usage(void) { fprintf(stderr, "Usage: %s [-aAl] [FILE]...\n", NAME); }

int main(int argc, char **argv) {
  int opt;
  bool show_hidden = false;
  bool show_long = false;
  bool no_dot = false;
  opterr = 0; /* Disables getopt printing errors, these will print with usage */
  while ((opt = getopt(argc, argv, "aAl")) != -1) {
    switch (opt) {
    case 'a':
      show_hidden = true;
      break;
    case 'l':
      show_long = true;
      break;
    case 'A':
      show_hidden = true;
      no_dot = true;
      break;
    default:
      fprintf(stderr, "%s: invalid option -- '%c'\n", NAME, opt);
      usage();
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
    if (!show_hidden && namelist[i]->d_name[0] == '.' ||
        no_dot && (strcmp(namelist[i]->d_name, ".") == 0 ||
                   strcmp(namelist[i]->d_name, "..") == 0)) {
      free(namelist[i]);
      continue;
    }
    if (show_long) {
      struct stat statbuf;
      if (lstat(namelist[i]->d_name, &statbuf) == -1) {
        LONG_ERROR(namelist[i]->d_name, i, n);
      }
      if (printlong(&statbuf)) {
        LONG_ERROR(namelist[i]->d_name, i, n);
      }
    }
    printf("%s\n", namelist[i]->d_name);
    free(namelist[i]);
  }

  free(namelist);
  return 0;
}
