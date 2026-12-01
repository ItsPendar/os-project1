#include "kernel/types.h"
#include "user/user.h"

#define HOG_TICKS 900 // > AGING_LIMIT: workers age from queue 3 to 2
#define RUN_TICKS 300 // HOG+RUN < 2*AGING_LIMIT: they stay in queue 2

static struct pinfo pi[64];

static int
my_queue(void)
{
  int me = getpid();
  int n = getprocs(pi, 64);
  for (int i = 0; i < n; i++)
    if (pi[i].pid == me)
      return pi[i].queue;
  return 0;
}

static void
worker(char *name, int burst, int start)
{
  unsigned long count = 0;

  while (uptime() < start + HOG_TICKS + RUN_TICKS)
    count++;
  printf("%s burst=%d queue=%d count=%d\n", name, burst, my_queue(),
         (int)(count / 1000));
  exit(0);
}

int
main(void)
{
  int start = uptime();
  int burst[3] = {2, 10, 30};
  char *name[3] = {"A", "B", "C"};

  if (fork() == 0) { // hog: runs first (FCFS), starves the workers
    while (uptime() < start + HOG_TICKS)
      ;
    exit(0);
  }
  for (int i = 0; i < 3; i++) {
    int pid = fork();
    if (pid == 0)
      worker(name[i], burst[i], start);
    setsjf(pid, burst[i], 90);
  }
  while (wait(0) > 0);
  exit(0);
}