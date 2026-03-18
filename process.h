#ifndef PROCESS_H
#define PROCESS_H

typedef struct {
    int pid;
    char name[50];
    char state[20];
    int background;
} process;

void add_process(int pid, char *name, char *state, int background);
void update_process(int pid, char *state);
void print_process_table();
void print_jobs();
void kill_process(int pid);

#endif
