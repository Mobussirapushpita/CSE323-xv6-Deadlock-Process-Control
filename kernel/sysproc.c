#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "vm.h"

uint64
sys_deadlockinfo(void)
{
  deadlockinfo();
  return 0;
}

uint64
sys_fakewaitlocka(void)
{
  int duration;
  uint start_ticks;
  struct proc *p = myproc();

  argint(0, &duration);

  acquire(&tickslock);
  start_ticks = ticks;
  release(&tickslock);

  acquire(&p->lock);
  p->is_waiting = 1;
  p->wait_start_time = ticks;
  p->deadlock_warned = 0;

  p->wait_resource[0] = 'L';
  p->wait_resource[1] = 'o';
  p->wait_resource[2] = 'c';
  p->wait_resource[3] = 'k';
  p->wait_resource[4] = ' ';
  p->wait_resource[5] = 'A';
  p->wait_resource[6] = '\0';
  release(&p->lock);

  while(1){
    acquire(&tickslock);
    if(ticks - start_ticks >= duration){
      release(&tickslock);
      break;
    }
    sleep(&ticks, &tickslock);
    release(&tickslock);
  }

  acquire(&p->lock);
  p->is_waiting = 0;
  p->wait_start_time = 0;
  p->wait_resource[0] = '\0';
  release(&p->lock);

  return 0;
}

uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  kexit(n);
  return 0;  // not reached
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

  if(t == SBRK_EAGER || n < 0) {
    if(growproc(n) < 0) {
      return -1;
    }
  } else {
    // Lazily allocate memory for this process: increase its memory
    // size but don't allocate memory. If the processes uses the
    // memory, vmfault() will allocate it.
    if(addr + n < addr)
      return -1;
    if(addr + n > TRAPFRAME)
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
  if(n < 0)
    n = 0;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(killed(myproc())){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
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
