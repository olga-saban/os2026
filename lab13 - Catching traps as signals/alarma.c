/* alarma.c - a timer interrupt, delivered as the signal SIGALRM.
 * The kernel interrupts us after one second and runs our handler.
 * Build: gcc -Wall -Wextra -o alarma alarma.c    Run: ./alarma
 */
#include <stdio.h>
#include <unistd.h>
#include <signal.h>

volatile sig_atomic_t ticks = 0;

void on_alarm(int sig) {            /* runs when the timer fires */
    (void)sig;
    ticks = 1;
}

int main(void) {
    struct sigaction sa = {0};
    sa.sa_handler = on_alarm;
    sigaction(SIGALRM, &sa, NULL);  /* install the handler */

    printf("waiting for the timer...\n");
    alarm(1);                       /* ask the kernel to interrupt us in 1s */
    pause();                        /* sleep until a signal arrives */
    printf("interrupted! ticks = %d\n", ticks);
    return 0;
}
