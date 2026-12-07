# CHANGES outside the new files
These are the edits made inside the shared xv6 tree for this lab (the full tree is in `xv6-riscv/`). New files in this folder are complete; apply the snippets below at the same places.

# Lab 14 — backtrace + alarm (syscalls 27, 28)
User files: `user/bttest.c`, `user/alarmtest.c`. Makefile UPROGS: `$U/_alarmtest\`, `$U/_bttest\`.

### kernel/riscv.h  (`kernel/riscv.h`)
```c
// read the frame pointer s0 (new)
static inline uint64
r_fp()
{
  uint64 x;
  asm volatile("mv %0, s0" : "=r" (x) );
  return x;
}
```

### kernel/defs.h  (`kernel/defs.h`)
```c
void            backtrace(void); // new
```

### kernel/printk.c  (`kernel/printk.c`)
```c
// Walk up the stack through the frame pointers and print the return addresses.
void
backtrace(void)
{
  uint64 fp = r_fp();
  uint64 top = PGROUNDUP(fp);
  printk("backtrace:\n");
  while (fp < top) {
    printk("%p\n", (void*)*(uint64*)(fp - 8));   // return address
    fp = *(uint64*)(fp - 16);             // previous frame
  }
}
```

### kernel/sysproc.c: sys_pause() calls backtrace (for bttest)  (`kernel/sysproc.c`)
```c
sys_pause(void)
{
  backtrace(); // new
```

### kernel/syscall.h  (`kernel/syscall.h`)
```c
#define SYS_sigalarm 27 // new
#define SYS_sigreturn 28 // new
```

### user/user.h  (`user/user.h`)
```c
int sigalarm(int, void (*)()); // new: every n ticks call fn
int sigreturn(void); // new: return from the handler
```

### user/usys.pl  (`user/usys.pl`)
```perl
entry("sigalarm"); # new
entry("sigreturn"); # new
```

### kernel/proc.h: fields in struct proc  (`kernel/proc.h`)
```c
  int alarm_interval;             // new: call the handler every N ticks (0 = off)
  uint64 alarm_handler;           // new: user address of the handler
  int alarm_ticks;                // new: ticks since the last call
  int alarm_running;              // new: 1 while the handler runs
  struct trapframe alarm_saved;   // new: registers saved when the alarm fires
```

### kernel/proc.c: init in allocproc()  (`kernel/proc.c`)
```c
  p->alarm_interval = 0; p->alarm_ticks = 0; p->alarm_running = 0; p->alarm_handler = 0; // new
```

### kernel/sysproc.c  (`kernel/sysproc.c`)
```c
// sigalarm(n, fn): call fn every n timer ticks (n = 0 switches the alarm off).
uint64
sys_sigalarm(void)
{
  int n;
  uint64 fn;
  argint(0, &n);
  argaddr(1, &fn);
  struct proc *p = myproc();
  p->alarm_interval = n;
  p->alarm_handler = fn;
  p->alarm_ticks = 0;
  p->alarm_running = 0;
  return 0;
}

// sigreturn(): restore the registers saved when the alarm fired.
uint64
sys_sigreturn(void)
{
  struct proc *p = myproc();
  *p->trapframe = p->alarm_saved;   // epc, sp, ra, a0... exactly as they were
  p->alarm_running = 0;             // the handler may run again
  return p->trapframe->a0;          // syscall() writes this into a0: keep the old a0
}
```

### kernel/trap.c: usertrap()  (`kernel/trap.c`)
```c
  // Handle periodic alarms on timer interrupts.
  if (which_dev == 2) {
    if (p->alarm_interval > 0 && !p->alarm_running) {
      p->alarm_ticks++;
      if (p->alarm_ticks >= p->alarm_interval) {
        p->alarm_ticks = 0;
        p->alarm_running = 1;
        p->alarm_saved = *p->trapframe;
        p->trapframe->epc = p->alarm_handler;
      }
    }
    yield();
  }

  prepare_return();
```

### kernel/syscall.c: externs  (`kernel/syscall.c`)
```c
extern uint64 sys_sigalarm(void); // new
extern uint64 sys_sigreturn(void); // new
```

### kernel/syscall.c: table  (`kernel/syscall.c`)
```c
  [SYS_sigalarm] = sys_sigalarm, // new
  [SYS_sigreturn] = sys_sigreturn, // new
```

