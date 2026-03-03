#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_INPUT 1024
#define MAX_ARGS 64

void parse_input(char *input, char **args);

int main()
{
    char input[MAX_INPUT];
    char *args[MAX_ARGS];

    while (1)
    {
        printf("myshell> ");
        fgets(input, MAX_INPUT, stdin);

        // Remove newline
        input[strcspn(input, "\n")] = 0;

        if (strlen(input) == 0)
            continue;

        parse_input(input, args);

        if (strcmp(args[0], "exit") == 0)
            break;

        if (strcmp(args[0], "cd") == 0)
        {
            chdir(args[1]);
            continue;
        }

        pid_t pid = fork();

        if (pid == 0)
        {
            // Child
            execvp(args[0], args);
            perror("exec failed");
            exit(1);
        }
        else
        {
            // Parent
            wait(NULL);
        }
    }
    return 0;
}

void parse_input(char *input, char **args)
{
    int i = 0;
    args[i] = strtok(input, " ");

    while (args[i] != NULL && i < MAX_ARGS - 1)
    {
        i++;
        args[i] = strtok(NULL, " ");
    }
}
