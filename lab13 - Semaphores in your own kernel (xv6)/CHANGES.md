# CHANGES outside the new files
These are the edits made inside the shared xv6 tree for this lab (the full tree is in `xv6-riscv/`). New files in this folder are complete; apply the snippets below at the same places.

# Lab 13 — semaphores (syscalls 24, 25, 26)
New files: `kernel/sem.c`, `user/semtest.c`, `user/mix.c`.

Makefile: in OBJS `  $K/sem.o \`, and in UPROGS `\t$U/_semtest\` and `\t$U/_mix\`

### kernel/syscall.h  (`kernel/syscall.h`)
```c
#define SYS_sem_init 24 // new
#define SYS_sem_down 25 // new
#define SYS_sem_up 26 // new
```

### user/user.h  (`user/user.h`)
```c
int sem_init(int, int); // new: id, start value
int sem_down(int); // new: take one, or sleep
int sem_up(int); // new: give one back
```

### user/usys.pl  (`user/usys.pl`)
```perl
entry("sem_init"); # new
entry("sem_down"); # new
entry("sem_up"); # new
```

### kernel/syscall.c: externs  (`kernel/syscall.c`)
```c
extern uint64 sys_sem_init(void); // new
extern uint64 sys_sem_down(void); // new
extern uint64 sys_sem_up(void); // new
```

### kernel/syscall.c: table  (`kernel/syscall.c`)
```c
  [SYS_sem_init] = sys_sem_init, // new
  [SYS_sem_down] = sys_sem_down, // new
  [SYS_sem_up] = sys_sem_up, // new
```

