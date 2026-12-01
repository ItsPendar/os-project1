#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "vm.h"
#include "pinfo.h"

extern int getprocs_k(uint64 addr, int max);


uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  kexit(n);
  return 0; // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return kfork();
}

uint64
sys_wait(void)
{
  uint64 p;
  argaddr(0, &p);
  return kwait(p);
}

uint64
sys_sbrk(void)
{
  uint64 addr;
  int t;
  int n;

  argint(0, &n);
  argint(1, &t);
  addr = myproc()->sz;

  if (t == SBRK_EAGER || n < 0) {
    if (growproc(n) < 0) {
      return -1;
    }
  } else {
    // Lazily allocate memory for this process: increase its memory
    // size but don't allocate memory. If the processes uses the
    // memory, vmfault() will allocate it.
    if (addr + n < addr)
      return -1;
    if (addr + n > TRAPFRAME)
      return -1;
    myproc()->sz += n;
  }
  return addr;
}

uint64
sys_pause(void)
{
  int n;
  uint ticks0;

  argint(0, &n);
  if (n < 0)
    n = 0;
  acquire(&tickslock);
  ticks0 = ticks;
  while (ticks - ticks0 < n) {
    if (killed(myproc())) {
      release(&tickslock);
      return -1;
    }
    sleep_prepare(&ticks);
    release(&tickslock);
    sleep();
    acquire(&tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  argint(0, &pid);
  return kkill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

// setsjf(pid, burst, confidence)
// Sets the SJF parameters (Time Burst and Confidence) of the process
// with the given pid. Used by the SJF queue (queue 2) of the MLFQ scheduler.
// burst must be > 0 and confidence must be between 0 and 100.
// Returns 0 on success, -1 if the arguments are invalid or no such process exists.
uint64
sys_setsjf(void)
{
  int pid, burst, confidence;

  argint(0, &pid);
  argint(1, &burst);
  argint(2, &confidence);

  // reject invalid values
  if(burst <= 0 || confidence < 0 || confidence > 100)
    return -1;

  return set_sjf(pid, burst, confidence);
}

uint64
sys_getprocs(void)
{
  uint64 addr;  
  int max;
  argaddr(0, &addr);
  argint(1, &max);
  if(max < 0)
    return -1;
  return getprocs_k(addr, max);
}

// setnice(pid, nice)
// Sets the nice value of the process with the given pid and updates its weight.
// nice must be in [-20, 19]. Returns 0 on success, -1 otherwise.
uint64
sys_setnice(void)
{
  int pid, nice;

  argint(0, &pid);
  argint(1, &nice);

  if (nice < -20 || nice > 19)
    return -1;

  return set_nice(pid, nice);
}