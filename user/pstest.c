#include "kernel/types.h"
#include "user/user.h"

static struct pinfo p[64];

int
main(void)
{
  int kids[3];
  int me = getpid();
  int fd[2];

  pipe(fd);

  for (int i = 0; i < 3; i++) {
    kids[i] = fork();
    if (kids[i] == 0) {
      char c;
      close(fd[1]);       // child must not hold the write end
      read(fd[0], &c, 1); // blocks: child stays SLEEPING
      exit(0);
    }
  }
  pause(5);

  int n = getprocs(p, 64);
  printf("all: %d\n", n);

  // every child must be listed with ppid == my pid and be SLEEPING (2)
  for (int i = 0; i < 3; i++) {
    int found = 0;
    for (int j = 0; j < n; j++) {
      if (p[j].pid == kids[i]) {
        found = 1;
        printf("child pid=%d ppid=%d state=%d %s\n", p[j].pid, p[j].ppid,
               p[j].state,
               (p[j].ppid == me && p[j].state == 2) ? "OK" : "WRONG");
      }
    }
    if (!found)
      printf("child pid=%d NOT FOUND\n", kids[i]);
  }

  n = getprocs(p, 2); // less than the number of processes
  printf("max=2: %d\n", n);
  n = getprocs(p, 1000); // more than the number of processes
  printf("max=1000: %d\n", n);
  n = getprocs(p, -1); // invalid
  printf("max=-1: %d\n", n);

  pause(300); //for testing purposes(keeps the children alive for about 30 seconds)
  close(fd[0]);
  close(fd[1]); // children get EOF from read and exit
  while (wait(0) > 0)
    ;
  exit(0);
}