#include "myShell.h"
#include "myFunction.h"

/* A built-in command: its name, handler and a short description for `help`. */
typedef struct
{
    const char *name;
    void (*run)(char **args);
    const char *help;
} Builtin;

static void help(char **args);

static const Builtin BUILTINS[] = {
    {"echo", echo, "echo <text> [> file | >> file]"},
    {"cd", cd, "cd <dir>          change directory"},
    {"cp", cp, "cp <src> <dest>   copy a file"},
    {"mv", move, "mv <src> <dest>   move or rename a file"},
    {"delete", delete, "delete <file>     delete a file"},
    {"read", readd, "read <name>       read a line from the user"},
    {"wc", wordCount, "wc -l|-w <file>   count lines or words"},
    {"help", help, "help              show this list"},
};

static const size_t BUILTIN_COUNT = sizeof(BUILTINS) / sizeof(BUILTINS[0]);

static void help(char **args)
{
    (void)args;
    puts("Built-in commands:");
    for (size_t i = 0; i < BUILTIN_COUNT; i++)
        printf("  %s\n", BUILTINS[i].help);
    puts("  exit              quit the shell");
    puts("Any other command runs as a program. Supports |, > and >>.");
}

// Prints the banner shown when the shell starts
void welcome(void)
{
    puts("=====================================");
    puts("   Welcome to myShell");
    puts("   Type 'help' for commands, 'exit' or Ctrl+D to quit");
    puts("=====================================");
}

/* Returns the index of the first > or >> argument, or -1. Sets *append for >>. */
static int findRedirect(char **args, int *append)
{
    for (int i = 0; args[i] != NULL; i++)
    {
        if (strcmp(args[i], ">>") == 0 || strcmp(args[i], ">") == 0)
        {
            *append = args[i][1] == '>';
            return i;
        }
    }
    return -1;
}

/* Handles `cmd1 | cmd2`. splitInput/splitAfterPipe modify the input, so this runs first. */
static void runPipe(char *input)
{
    int pipeIndex = -1;
    char **beforePipe = splitInput(input, &pipeIndex);

    if (pipeIndex == -1)
    {
        fprintf(stderr, "Invalid pipe syntax\n");
        free(beforePipe);
        return;
    }

    char **afterPipe = splitAfterPipe(input, pipeIndex);

    if (beforePipe[0] == NULL || afterPipe[0] == NULL)
        fprintf(stderr, "Invalid pipe command\n");
    else
        mypipe(beforePipe, afterPipe);

    free(beforePipe);
    free(afterPipe);
}

static void runCommand(char **args)
{
    int append = 0;
    int redirectIndex = findRedirect(args, &append);

    if (redirectIndex != -1)
    {
        if (strcmp(args[0], "echo") == 0)
            echoToFile(args, redirectIndex, append);
        else
            runWithRedirect(args, redirectIndex, append);
        return;
    }

    for (size_t i = 0; i < BUILTIN_COUNT; i++)
    {
        if (strcmp(args[0], BUILTINS[i].name) == 0)
        {
            BUILTINS[i].run(args);
            return;
        }
    }

    systemCall(args);
}

int main(void)
{
    welcome();

    while (1)
    {
        getLocation();

        char *input = getInputFromUser();

        if (strcmp(input, "exit") == 0 || strncmp(input, "exit ", 5) == 0)
            logout(input);

        if (strchr(input, '|') != NULL)
        {
            runPipe(input);
        }
        else
        {
            char **arguments = splitArgument(input);
            if (arguments != NULL && arguments[0] != NULL)
                runCommand(arguments);
            free(arguments);
        }

        free(input);
    }

    return 0;
}
