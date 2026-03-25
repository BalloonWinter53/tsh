#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *read_line() {
  char *line = NULL;
  size_t bufsize = 0; // have getline allocate a buffer for us

  if (getline(&line, &bufsize, stdin) == -1){
    if (feof(stdin)) {
      exit(EXIT_SUCCESS);  // We recieved an EOF
    } else  {
      perror("readline");
      exit(EXIT_FAILURE);
    }
  }

  return line;
}

char **split_line(char *line) {
    int bufsize = 64, position = 0;
    char **tokens = (char **)malloc(bufsize * sizeof(char*));
    char *token;

    if (!tokens) {
        fprintf(stderr, "ttsh: allocation error\n");
        exit(EXIT_FAILURE);
    }

    token = strtok(line, " \t\r\n\a");
    while (token != NULL) {
        tokens[position] = token;
        position++;

        if (position >= bufsize) {
            bufsize += 64;
            tokens = (char **)realloc(tokens, bufsize * sizeof(char*));
            if (!tokens) {
                fprintf(stderr, "ttsh: allocation error\n");
                exit(EXIT_FAILURE);
            }
        }

        token = strtok(NULL, " \t\r\n\a");
    }
    tokens[position] = NULL;
    return tokens;
}

int execute(char **args) {
    if (args[0] == NULL) {
        // An empty command was entered.
        return 1;
    }

    // Here you would add code to handle built-in commands like "cd", "exit", etc.
    // For now, we'll just print the command and its arguments.

    printf("Command: %s\n", args[0]);
    for (int i = 1; args[i] != NULL; i++) {
        printf("Argument %d: %s\n", i, args[i]);
    }

    return 1; // Return 1 to continue the loop
}

int shell_loop() {
    char *line;
    char **args;
    int status;

    do {
        printf("ttsh> ");
        line = read_line();
        args = split_line(line);
        status = execute(args);

        free(line);
        free(args);
    } while (status);

    return 0;
}

int main(int argc, char **argv) {
    shell_loop();

    return EXIT_SUCCESS;
}