#include <stdio.h>
#include <signal.h>
#include "signals.h"

void handle_sigint(int sig) {
    printf("\nmyOS> ");
    fflush(stdout);
}

void init_signals() {
    signal(SIGINT, handle_sigint);
}
