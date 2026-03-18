#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <readline/readline.h>
#include <readline/history.h>

#include "parser.h"
#include "executor.h"
#include "signals.h"
#include "autocomplete.h"

#define HISTORY_FILE "history.txt"
#define MAX_HISTORY 30

int main() {
    char *input;
    char *args[100];

    init_signals();
    init_autocomplete();

    read_history(HISTORY_FILE);

    while (1) {
        input = readline("myOS> ");

        if (!input) {
            printf("\nExiting myOS...\n");
            break;
        }

        if (strlen(input) == 0) {
            free(input);
            continue;
        }

        add_history(input);
        append_history(1, HISTORY_FILE);

        if (history_length > MAX_HISTORY) {
            remove_history(0);
        }

        parse_input(input, args);
        execute_command(args);

        free(input);
    }

    return 0;
}
