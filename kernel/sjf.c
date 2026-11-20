#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "spinlock.h"

// Linear Congruential Generator:
//   x(n+1) = (a * x(n) + c) mod m,  with m = 2^32
// Parameters from Numerical Recipes. They satisfy the Hull-Dobell theorem,
// so the generator has the full period 2^32.
#define LCG_A 1664525U
#define LCG_C 1013904223U

static uint lcg_state = 12345; // seed
static struct spinlock lcg_lock;

void
lcg_init(void)
{
  initlock(&lcg_lock, "lcg");
}

// Returns a pseudo-random number in [0, 99].
// The low bits of a power-of-two LCG are weak, so we use the high bits.
int
lcg_rand(void)
{
  uint x;

  acquire(&lcg_lock);
  lcg_state = LCG_A * lcg_state + LCG_C; // uint arithmetic wraps mod 2^32
  x = lcg_state;
  release(&lcg_lock);

  return (x >> 16) % 100;
}