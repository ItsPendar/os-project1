#include "kernel/types.h"
#include "user/user.h"

static struct pinfo p[64];

static void
report(char *who)
{
  int me = getpid();
  int n = getprocs(p, 64);
  for(int i = 0; i < n; i++)
    if(p[i].pid == me)
      printf("%s pid %d: queue %d (tick %d)\n", who, me, p[i].queue, uptime());
}

int
main(void)
{
  int start = uptime();
  int hog_ticks = 1700;     // longer than 2 x AGING_LIMIT (800)
  if(fork() == 0){           // hog: first to run, never sleeps, never preempted
    while(uptime() < start + hog_ticks)
      ;
    report("hog   ");
    exit(0);
  }
  for(int i = 0; i < 2; i++){
    if(fork() == 0){         // waiters: stay RUNNABLE while the hog runs
      report("waiter(start)");   // first time they get the CPU
      exit(0);
    }
  }
  while(wait(0) > 0)
    ;
  exit(0);
}