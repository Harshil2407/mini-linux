#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <signal.h>

#include "executor.h"
#include "builtins.h"
#include "process.h"

void execute_command(char **args) {

    if (args[0] == NULL) return;

    // 🔥 Check built-in commands first
    if (handle_builtin(args)) return;

    // 🔥 Check for background process (&)
    int background = 0;
    int i = 0;

    while (args[i] != NULL) {
        if (strcmp(args[i], "&") == 0) {
            background = 1;
            args[i] = NULL;  // remove '&'
            break;
        }
        i++;
    }

    // 🔥 Create child process
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        return;
    }

    if (pid == 0) {
        // 🔥 CHILD PROCESS

        // Restore default Ctrl+C behavior
        signal(SIGINT, SIG_DFL);

        execvp(args[0], args);

        // If exec fails
        perror("Execution failed");
        exit(1);

    } else {
        // 🔥 PARENT PROCESS

        // Add to process table (FIXED: 4 arguments)
        add_process(pid, args[0], "Running", background);

        if (!background) {
            // Foreground → wait
            waitpid(pid, NULL, 0);

            // Update state after completion
            update_process(pid, "Terminated");

        } else {
            // Background → don't wait
            printf("Background PID: %d\n", pid);
        }
    }
}
