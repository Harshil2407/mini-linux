#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#include "builtins.h"
#include "process.h"
#include "compare.h"

int handle_builtin(char **args) {

    if (args[0] == NULL) return 1;

    // 🔥 EXIT
    if (strcmp(args[0], "exit") == 0) {
        printf("Exiting myOS...\n");
        exit(0);
    }

    // 🔥 CD
    if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            printf("cd: missing argument\n");
        } else {
            if (chdir(args[1]) != 0) {
                perror("cd failed");
            }
        }
        return 1;
    }

    // 🔥 HELP
    if (strcmp(args[0], "help") == 0) {
        printf("\nAvailable Commands:\n");
        printf("cd <dir>\nexit\nps\njobs\nkill <pid>\ncompare\nhelp\n\n");
        return 1;
    }

    // 🔥 PROCESS TABLE
    if (strcmp(args[0], "ps") == 0) {
        print_process_table();
        return 1;
    }

    // 🔥 JOBS
    if (strcmp(args[0], "jobs") == 0) {
        print_jobs();
        return 1;
    }

    // 🔥 KILL
    if (strcmp(args[0], "kill") == 0) {
        if (args[1] != NULL) {
            kill_process(atoi(args[1]));
        } else {
            printf("Usage: kill <pid>\n");
        }
        return 1;
    }

    // 🔥 COMPARE
    if (strcmp(args[0], "compare") == 0) {
        run_comparison();
        return 1;
    }

    return 0;
}
