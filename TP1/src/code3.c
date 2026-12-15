#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include "code3.h"

#define WELCOME_MSG "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define PROMPT "enseash % "
#define CMD_BUF_SIZE 1024
#define BYE_MSG "Bye..\n"
#define EXIT_MSG "exit"





/* This code is the same as code2.c , check out the main()   */


/* Description :
-Display the initial welcome  " Bienvenue dans le Shell ENSEA"
*/
stat
static void display_welcome(void) {
    size_t len = strnlen(WELCOME_MSG, sizeof(WELCOME_MSG));
    (void)write(STDOUT_FILENO, WELCOME_MSG, len);
}


/*
-Description : Display a classic prompt 
- Input parameters : nothing /tableflip/ 
- Output parameters : nothing /tablflip/ BUT this fonction write on the shell the prompt that has been played such as enseash % 
*/
static void display_prompt(void) {
    size_t len = strnlen(PROMPT, sizeof(PROMPT));
    (void)write(STDOUT_FILENO, PROMPT, len);
}



/*
- Description : read the command line typed by the user 
- Input parameters :
    char* buf  : buffer that contains the char displayed by the user
    size_t size: size of what has been displayed 
- Output parameters : 
    ssize_t bytez_read : return the size of the bytes read 
*/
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



/*
- Descitpion :  Execute a  command (without arguments)
- Input parameters : 
    const char* cmd : the command 
- Output parameters : 
    actually nothing because it's a void but display the command on the shell 
*/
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