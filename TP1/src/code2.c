#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include "code2.h"

#define WELCOME_MSG "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define PROMPT "enseash % "
#define CMD_BUF_SIZE 1024 


/* This first part is the same as code1.c, check out NEW PART */

/* Description :
-Display the initial welcome  " Bienvenue dans le Shell ENSEA"
*/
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



/* NEW PART OF THE CODE !!!!! */


/*
- Description : read the command line typed by the user 
- Input parameters :
    char* buf  : buffer that contains the char displayed by the user
    size_t size: size of what has been displayed 
- Output parameters : 
    ssize_t bytez_read : return the size of the bytes read 
*/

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




/*
- Descitpion :  Execute a  command (without arguments)
- Input parameters : 
    const char* cmd : the command 
- Output parameters : 
    actually nothing because it's a void but display the command on the shell 
*/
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


