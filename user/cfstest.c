#include "kernel/types.h"
#include "user/user.h"

#define RUN_TICKS 300

int
main(void)
{
  int start = uptime();
  int nices[3] = {0, 5, 10};
  int fd[2];

  pipe(fd);
  for (int i = 0; i < 3; i++) {
    int pid = fork();
    if (pid == 0) {
      unsigned long count = 0;
      while (uptime() < start + RUN_TICKS)
        count++;
      int res[2] = {nices[i], (int)(count / 1000)};
      write(fd[1], res, sizeof(res));
      exit(0);
    }
    setnice(pid, nices[i]);
  }
  for (int i = 0; i < 3; i++) {
    int res[2];
    read(fd[0], res, sizeof(res));
    printf("nice=%d count=%d\n", res[0], res[1]);
  }
  while (wait(0) > 0)
    ;
  exit(0);
}