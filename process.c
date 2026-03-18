#include <stdio.h>
#include <string.h>
#include <signal.h>
#include "process.h"

#define MAX_PROCESSES 100

process table[MAX_PROCESSES];
int count = 0;

// 🔥 Add new process
void add_process(int pid, char *name, char *state, int background) {
    if (count >= MAX_PROCESSES) return;

    table[count].pid = pid;
    strcpy(table[count].name, name);
    strcpy(table[count].state, state);
    table[count].background = background;
    count++;
}

// 🔥 Update process state
void update_process(int pid, char *state) {
    for (int i = 0; i < count; i++) {
        if (table[i].pid == pid) {
            strcpy(table[i].state, state);
            return;
        }
    }
}

// 🔥 Print full process table
void print_process_table() {
    printf("\nPID\tNAME\t\tSTATE\n");

    for (int i = 0; i < count; i++) {
        printf("%d\t%s\t\t%s\n",
               table[i].pid,
               table[i].name,
               table[i].state);
    }

    printf("\n");
}

// 🔥 Print only background jobs
void print_jobs() {
    printf("\nBackground Jobs:\n");
    printf("PID\tNAME\t\tSTATE\n");

    for (int i = 0; i < count; i++) {
        if (table[i].background && strcmp(table[i].state, "Running") == 0) {
            printf("%d\t%s\t\t%s\n",
                   table[i].pid,
                   table[i].name,
                   table[i].state);
        }
    }

    printf("\n");
}

// 🔥 Kill process
void kill_process(int pid) {
    int found = 0;

    for (int i = 0; i < count; i++) {
        if (table[i].pid == pid) {
            found = 1;

            if (kill(pid, SIGKILL) == 0) {
                printf("Process %d killed successfully\n", pid);
                strcpy(table[i].state, "Terminated");
            } else {
                perror("Kill failed");
            }

            return;
        }
    }

    if (!found) {
        printf("No such process with PID %d\n", pid);
    }
}
