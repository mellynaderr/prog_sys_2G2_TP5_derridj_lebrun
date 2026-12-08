#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define WELCOME_MSG "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define PROMPT "enseash % "
#define CMD_BUF_SIZE 1024


/* This first part is the same as code1.c */

/* message of welcome */
static void display_welcome(void) {
    size_t len = strnlen(WELCOME_MSG, sizeof(WELCOME_MSG));
    (void)write(STDOUT_FILENO, WELCOME_MSG, len);
}

/* Display  shell prompt */
static void display_prompt(void) {
    size_t len = strnlen(PROMPT, sizeof(PROMPT));
    (void)write(STDOUT_FILENO, PROMPT, len);
}









/* New part of the code  ! */


/* Read a command line from the user    */
static ssize_t read_command(char* buf, size_t size) {
    /* contains what the user types on the shell */
    ssize_t bytes_read = read(STDIN_FILENO, buf, size - 1);


    /* nothing has been written :c  */
    if (bytes_read <= 0) {
        return bytes_read;
    }

    buf[bytes_read] = '\0'; // add a '\0' at the end of each char 
    size_t len = strnlen(buf, (size_t)bytes_read); // pick up the size of whats have been typed on the shell 
   
    /*in case of carriage return */ 
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    }

    return bytes_read;
}




/* Execute a  command (without arguments)*/
static void execute_simple_command(const char* cmd) {
    
    /* copy the shell*/
    pid_t pid = fork();

    /* error process , the fork didnt worked */
    if (pid < 0) {
        perror("fork");
        return;
    }
    /* cas du controle D */
    if (pid == 0) {

        /* Child process: replace with the requested command */
        execlp(cmd, cmd, NULL);
        perror("exec");
        _exit(EXIT_FAILURE);
    }

    /* Parent process: wait until the child finishes */
    if (wait(NULL) < 0) {
        perror("wait");
    }
}





int main(void) {
    char cmd[CMD_BUF_SIZE];

    display_welcome();

    while (1) {
        display_prompt();

        /* read what the user typed*/
        ssize_t bytes_read = read_command(cmd, sizeof(cmd));
        if (bytes_read < 0) {
            perror("read");
            break;
        }
        if (bytes_read == 0) {
            /* End of file */
            break;
        }
        

        if (strnlen(cmd, sizeof(cmd)) > 0) {
            execute_simple_command(cmd);
        }
    }

    return EXIT_SUCCESS;

}


