# CHANGES outside the new files
These are the edits made inside the shared xv6 tree for this lab (the full tree is in `xv6-riscv/`). New files in this folder are complete; apply the snippets below at the same places.

# Lab 10 — trace (syscall 23)

Makefile UPROGS: `\t$U/_trace\`

### kernel/syscall.h  (`kernel/syscall.h`)
```c
#define SYS_trace 23 // new
```

### user/user.h  (`user/user.h`)
```c
int trace(int); // new
```

### user/usys.pl  (`user/usys.pl`)
```perl
entry("trace"); # new
```

### kernel/proc.h: field in struct proc  (`kernel/proc.h`)
```c
  int trace_mask;                  // new: which calls to print
```

### kernel/sysproc.c  (`kernel/sysproc.c`)
```c
uint64
sys_trace(void)
{
  int mask;
  argint(0, &mask);
  myproc()->trace_mask = mask;
  return 0;
}
```

### kernel/syscall.c: extern  (`kernel/syscall.c`)
```c
extern uint64 sys_trace(void); // new
```

### kernel/syscall.c: table  (`kernel/syscall.c`)
```c
  [SYS_trace] = sys_trace, // new
```

### kernel/syscall.c: names  (`kernel/syscall.c`)
```c
static char *syscallnames[] = {
  [SYS_fork] "fork", [SYS_exit] "exit", [SYS_wait] "wait",
  [SYS_pipe] "pipe", [SYS_read] "read", [SYS_kill] "kill",
  [SYS_exec] "exec", [SYS_fstat] "fstat", [SYS_chdir] "chdir",
  [SYS_dup] "dup", [SYS_getpid] "getpid", [SYS_sbrk] "sbrk",
  [SYS_pause] "pause", [SYS_uptime] "uptime", [SYS_open] "open",
  [SYS_write] "write", [SYS_mknod] "mknod", [SYS_unlink] "unlink",
  [SYS_link] "link", [SYS_mkdir] "mkdir", [SYS_close] "close",
  [SYS_sync] "sync", [SYS_trace] "trace",
};
```

### kernel/syscall.c: print, in syscall()  (`kernel/syscall.c`)
```c
    p->trapframe->a0 = syscalls[num]();
    if ((p->trace_mask >> num) & 1) // new
      printk("%d: syscall %s -> %ld\n", // new
             p->pid, syscallnames[num], p->trapframe->a0);
```

### kernel/proc.c: inherit in fork()  (`kernel/proc.c`)
```c
  np->trace_mask = p->trace_mask; // new
```

