# Lab 18 — user-level threads
No kernel changes. Files: `user/uthread.c`, `user/uthread_switch.S`.

Makefile: add `\t$U/_uthread\` to UPROGS, plus these 3 lines at the end of the file (recipe lines start with a TAB):
```make
$U/_uthread: $U/uthread.o $U/uthread_switch.o $(ULIB) $U/user.ld
	$(LD) $(LDFLAGS) -T $U/user.ld -o $U/_uthread $U/uthread.o $U/uthread_switch.o $(ULIB)
	$(OBJDUMP) -S $U/_uthread > $U/uthread.asm
```
