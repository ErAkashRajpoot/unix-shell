#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_TOKENS 64
#define DELIM " \t\r\n"

int main() {
    char *line = NULL;
    size_t len = 0;
    ssize_t nread;

    // Ignore Ctrl+C in the shell itself
    signal(SIGINT, SIG_IGN);
    pid_t shell_pgid = getpid();
    setpgid(shell_pgid, shell_pgid);

    // Give control of terminal to the shell
    tcsetpgrp(STDIN_FILENO, shell_pgid);
    signal(SIGTTOU, SIG_IGN); // Ignore background write to terminal
    signal(SIGTTIN, SIG_IGN); // Ignore background read from terminal

    while (1) {
        printf("akashsh> ");
        fflush(stdout);
        nread = getline(&line, &len, stdin);
        if (nread == -1) break; // EOF (Ctrl+D)

        // strip newline
        if (nread > 0 && line[nread-1] == '\n') line[nread-1] = '\0';
        if (line[0] == '\0') continue;

        // tokenize input
        char *tokens[MAX_TOKENS];
        int ntok = 0;
        char *tok = strtok(line, DELIM);
        while (tok && ntok < MAX_TOKENS-1) {
            tokens[ntok++] = tok;
            tok = strtok(NULL, DELIM);
        }
        tokens[ntok] = NULL;
        if (ntok == 0) continue;

        // built-in: exit
        if (strcmp(tokens[0], "exit") == 0) break;

        // built-in: cd
        if (strcmp(tokens[0], "cd") == 0) {
            char *dir = (ntok > 1) ? tokens[1] : getenv("HOME");
            if (chdir(dir) != 0) perror("cd");
            continue;
        }

        // check background job ('&')
        int background = 0;
        if (ntok > 0 && strcmp(tokens[ntok-1], "&") == 0) {
            background = 1;
            tokens[ntok-1] = NULL; // remove '&'
        }

        pid_t pid = fork();
        if (pid == 0) {
            // child restores default Ctrl+C
            signal(SIGINT, SIG_DFL);

            execvp(tokens[0], tokens);
            perror("exec");
            _exit(EXIT_FAILURE);
        } else if (pid > 0) {
            if (!background) {
                setpgid(pid, pid);
                
		tcsetpgrp(STDIN_FILENO, pid);
		
		int status;
		waitpid(pid, &status, 0);
		tcsetpgrp(STDIN_FILENO, getpid());
            } else {
                printf("[bg] started pid %d\n", pid);
            }
        }
    }

    free(line);
    printf("\n");
    return 0;
}

