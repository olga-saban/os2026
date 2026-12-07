// alarmtest.c: tests for sigalarm / sigreturn (Lab 14).
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

volatile static int count;

void
periodic(void)
{
  count = count + 1;
  printf("alarm!\n");
  sigreturn();
}

void
slow_handler(void)
{
  count++;
  printf("alarm!\n");
  if (count > 1) {
    printf("test2 failed: alarm handler called more than once\n");
    exit(1);
  }
  for (int i = 0; i < 1000*500000; i++)
    asm volatile("nop");
  sigalarm(0, 0);
  sigreturn();
}

void
test0(void)
{
  int i;
  printf("test0 start\n");
  count = 0;
  sigalarm(2, periodic);
  for (i = 0; i < 1000*500000; i++) {
    if ((i % 1000000) == 0)
      write(2, ".", 1);
    if (count > 0)
      break;
  }
  sigalarm(0, 0);
  if (count > 0)
    printf("test0 passed\n");
  else
    printf("\ntest0 failed: the kernel never called the alarm handler\n");
}

void __attribute__ ((noinline))
foo(int i, int *j)
{
  if ((i % 2500000) == 0)
    write(2, ".", 1);
  *j += 1;
}

void
test1(void)
{
  int i, j;
  printf("test1 start\n");
  count = 0;
  j = 0;
  sigalarm(2, periodic);
  for (i = 0; i < 500000000; i++) {
    if (count >= 2)
      break;
    foo(i, &j);
  }
  sigalarm(0, 0);
  if (count < 2)
    printf("\ntest1 failed: too few calls to the handler\n");
  else if (i != j)
    printf("\ntest1 failed: foo() executed fewer times than it was called\n");
  else
    printf("test1 passed\n");
}

void
test2(void)
{
  int i;
  printf("test2 start\n");
  count = 0;
  sigalarm(2, slow_handler);
  for (i = 0; i < 1000*500000; i++) {
    if ((i % 1000000) == 0)
      write(2, ".", 1);
    if (count > 0)
      break;
  }
  sigalarm(0, 0);
  if (count == 1)
    printf("test2 passed\n");
  else
    printf("\ntest2 failed\n");
}

int
main(int argc, char *argv[])
{
  printf("alarmtest starting\n");
  test0();
  test1();
  test2();
  exit(0);
}
