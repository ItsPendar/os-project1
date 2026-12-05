#include "kernel/types.h"
#include "user/user.h"

#define HOG_TICKS 900 // > AGING_LIMIT (800): waiters go from queue 3 to 2

static struct pinfo pi[64];

// print queue and wait time of every other process (like ps)
static void
snapshot(int start)
{
  int n = getprocs(pi, 64);
  printf("tick %d:\n", uptime() - start);
  for (int i = 0; i < n; i++)
    if (pi[i].pid != getpid())
      printf("  pid %d %s queue=%d wait=%d\n", pi[i].pid, pi[i].name,
             pi[i].queue, pi[i].wait_time);
}

int
main(void)
{
  int start = uptime();

  if (fork() == 0) { // hog: runs first (FCFS), the waiters starve
    snapshot(start); // new processes are in queue 3, sh is in queue 1
    while (uptime() < start + HOG_TICKS - 20)
      ;
    snapshot(start); // waiters have been promoted to queue 2
    exit(0);
  }
  for (int i = 0; i < 2; i++) {
    if (fork() == 0) { // waiters: do not run until the hog is done
      exit(0);
    }
  }
  while (wait(0) > 0)
    ;
  exit(0);
}