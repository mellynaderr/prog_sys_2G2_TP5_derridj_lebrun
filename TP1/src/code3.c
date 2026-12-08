#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define WELCOME_MSG "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define PROMPT "enseash % "
#define CMD_BUF_SIZE 1024
#define BYE_MSG "Bye..\n"
#define EXIT_MSG "exit"





/* This first part is the same as code2.c , check the main()  */

/* Display the initial welcome message */
static void display_welcome(void) {
    size_t len = strnlen(WELCOME_MSG, sizeof(WELCOME_MSG));
    (void)write(STDOUT_FILENO, WELCOME_MSG, len);
}

/* Display the shell prompt */
static void display_prompt(void) {
    size_t len = strnlen(PROMPT, sizeof(PROMPT));
    (void)write(STDOUT_FILENO, PROMPT, len);
}

/* Read a command line*/
static ssize_t read_command(char *buf, size_t size) {
    ssize_t bytes_read = read(STDIN_FILENO, buf, size - 1);
    if (bytes_read <= 0) {
        return bytes_read;
    }

    buf[bytes_read] = '\0';

    size_t len = strnlen(buf, (size_t)bytes_read);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    }

    return bytes_read;
}

/* Execute a simple command  */
static void execute_simple_command(const char *cmd) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return;
    }

    if (pid == 0) {
        /* Child process: replace image with the requested command */
        execlp(cmd, cmd, (char *)NULL);
        perror("exec");
        _exit(EXIT_FAILURE);
    }

    /* Parent process: wait until the child finishes */
    if (wait(NULL) < 0) {
        perror("wait");
    }
}








/*NEW CHANGEMENT : in the main()  */



int main(void) {

    char cmd[CMD_BUF_SIZE];
    display_welcome();

    while (1) {

        display_prompt();

        /* read what has been written by the user */
        ssize_t bytes_read = read_command(cmd, sizeof(cmd));
        if (bytes_read < 0) {
            perror("read");
            break;
        }


        if (bytes_read == 0) {
            write(STDOUT_FILENO, BYE_MSG, strnlen(BYE_MSG, sizeof (BYE_MSG)));
            break;
        }

        if (strnlen(cmd, sizeof(cmd)) > 0) {
            if (strncmp(cmd, EXIT_MSG, sizeof(cmd)) == 0){
            write(STDOUT_FILENO, BYE_MSG, strnlen(BYE_MSG, sizeof (BYE_MSG)));
            break;
        }
            execute_simple_command(cmd);
        }
    }

    return EXIT_SUCCESS;
}