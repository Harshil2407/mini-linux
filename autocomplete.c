#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <readline/readline.h>
#include <readline/history.h>

// List of commands
static char *commands[] = {
    "cd",
    "exit",
    "help",
    "ps",
    "ls",
    "pwd",
    "who",
    "clear",
    "sleep",
    "echo",
    NULL
};

// Command generator
char *command_generator(const char *text, int state) {
    static int index, len;
    char *cmd;

    if (!state) {
        index = 0;
        len = strlen(text);
    }

    while ((cmd = commands[index++])) {
        if (strncmp(cmd, text, len) == 0) {
            return strdup(cmd);
        }
    }

    return NULL;
}

// Main completion function
char **my_completion(const char *text, int start, int end) {

    // 🔥 If first word → command completion
    if (start == 0) {
        return rl_completion_matches(text, command_generator);
    }

    // 🔥 Otherwise → use default file/directory completion
    return NULL;
}

// Initialize autocomplete
void init_autocomplete() {
    rl_attempted_completion_function = my_completion;

    // Bind TAB key
    rl_bind_key('\t', rl_complete);

    // Add space after completion
    rl_completion_append_character = ' ';
}
