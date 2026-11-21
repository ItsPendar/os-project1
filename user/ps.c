#include "kernel/types.h"
#include "user/user.h"

#define MAXP 64

static char *states[] = {
  "UNUSED", "USED", "SLEEPING", "RUNNABLE", "RUNNING", "ZOMBIE"
};

static struct pinfo procs[MAXP];  

static void
pads(char *s, int w)
{
  printf("%s", s);
  for(int i = strlen(s); i < w; i++)
    printf(" ");
}

static void
padi(int v, int w)
{
  int digits = 1;
  for(int t = v; t >= 10; t /= 10)
    digits++;
  printf("%d", v);
  for(int i = digits; i < w; i++)
    printf(" ");
}

int
main(void)
{
  int n = getprocs(procs, MAXP);
  if(n < 0){
    printf("ps: getprocs failed\n");
    exit(1);
  }

  pads("PID", 6);
  pads("PPID", 6);
  pads("STATE", 10);
  pads("SIZE", 8);
  printf("NAME\n");

  for(int i = 0; i < n; i++){
    int st = procs[i].state;
    char *sname = (st >= 0 && st < 6) ? states[st] : "???";

    padi(procs[i].pid, 6);
    padi(procs[i].ppid, 6);
    pads(sname, 10);
    padi((int)procs[i].sz, 8);
    printf("%s\n", procs[i].name);
  }

  exit(0);
}