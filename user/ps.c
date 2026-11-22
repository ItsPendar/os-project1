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
  pads("QUEUE", 7);
  pads("WAIT", 6);
  pads("BURST", 7);
  pads("CONF", 6);
  pads("NICE", 6);
  pads("VRUNTIME", 10);
  printf("NAME\n");

  for(int i = 0; i < n; i++){
    int st = procs[i].state;
    char *sname = (st >= 0 && st < 6) ? states[st] : "???";

    padi(procs[i].pid, 6);
    padi(procs[i].ppid, 6);
    pads(sname, 10);
    padi((int)procs[i].sz, 8);
    padi(procs[i].queue, 7);
    padi(procs[i].wait_time, 6);
    padi(procs[i].burst, 7);
    padi(procs[i].confidence, 6);
    padi(procs[i].nice, 6);
    padi((int)procs[i].vruntime, 10);
    printf("%s\n", procs[i].name);
  }

  exit(0);
}