#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  int pid = getpid();

  printf("setnice(self, 5)    = %d\n", setnice(pid, 5));    // expect 0
  printf("setnice(self, -20)  = %d\n", setnice(pid, -20));  // expect 0
  printf("setnice(self, 20)   = %d\n", setnice(pid, 20));   // expect -1
  printf("setnice(self, -21)  = %d\n", setnice(pid, -21));  // expect -1
  printf("setnice(9999, 0)    = %d\n", setnice(9999, 0));   // expect -1

  setnice(pid, 5);
  static struct pinfo p[64];
  int n = getprocs(p, 64);
  for (int i = 0; i < n; i++)
    if (p[i].pid == pid)
      printf("my nice in ps data = %d (expect 5)\n", p[i].nice);

  exit(0);
}