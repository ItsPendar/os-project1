#include "kernel/types.h"
#include "user/user.h"

static struct pinfo p[64]; 

int
main(void)
{
  for(int i = 0; i < 3; i++){
    if(fork() == 0){ 
      pause(50);
      exit(0);
    }
  }
  pause(5);
  int n = getprocs(p, 64);
  printf("all: %d\n", n);
  n = getprocs(p, 2);           //less than max
  printf("max=2: %d\n", n);
  n = getprocs(p, 1000);       //more than max
  printf("max=1000: %d\n", n);
  n = getprocs(p, -1);              //invalid 
  printf("max=-1: %d\n", n);
  while(wait(0) > 0);
  exit(0);
}