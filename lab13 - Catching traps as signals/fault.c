/* fault.c - a bad memory access is an exception: a trap the program did NOT ask for.
 * The kernel catches it and sends us SIGSEGV; we catch that and exit cleanly.
 * Build: gcc -Wall -Wextra -o fault fault.c    Run: ./fault
 */
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void on_segv(int sig) {
    (void)sig;
    const char *m = "caught SIGSEGV: a trap from a bad memory access\n";
    write(2, m, 48);
    _exit(1);
}

int main(void) {
    struct sigaction sa = {0};
    sa.sa_handler = on_segv;
    sigaction(SIGSEGV, &sa, NULL);

    printf("about to touch address 0...\n");
    fflush(stdout);
    int *p = NULL;
    *p = 42;                        /* illegal: the hardware traps into the kernel */
    printf("this line never runs\n");
    return 0;
}
