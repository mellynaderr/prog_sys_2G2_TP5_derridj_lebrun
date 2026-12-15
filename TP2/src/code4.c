#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include "code4.h"

#define WELCOME_MSG "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define PROMPT_BASE "enseash"
#define PROMPT_END " % "
#define BYE_MSG "Bye..\n"
#define EXIT_CMD "exit"
#define CMD_BUF_SIZE 1024
#define PROMPT_BUF_SIZE 128

typedef struct {
    int has_status;
    int is_signal;
    int value;
} exec_status_t;





/* Display the initial welcome  " Bienvenue dans le Shell ENSEA"*/
static void display_welcome(void) {
    size_t len = strnlen(WELCOME_MSG, sizeof(WELCOME_MSG));
    (void)write(STDOUT_FILENO, WELCOME_MSG, len);
}




/*
 - Description  : Display the shell prompt, including previous exit code or signal if available 
 - Input parameters : last_status ( exec_status_t) is the status of the latest input displayed 
 - output parameters  : ( actually nothing because its  a void) BUT display on the terminal the status of a signal or if 
 the process has been ended/ kill  or the classic prompt (as before in code2/code3)
*/
static void display_prompt(exec_status_t last_status) {
    char prompt[PROMPT_BUF_SIZE];
    int written;
    
    // If the latest status was 0 ( nothing )=> end 
    if (last_status.has_status==0) {
        written = snprintf(prompt, sizeof(prompt), "%s%s", PROMPT_BASE, PROMPT_END);

    // if the latest status is a signal , print its value and end 
    } else if (last_status.is_signal) {
        written = snprintf(prompt, sizeof(prompt), "%s [sign:%d]%s",
                           PROMPT_BASE, last_status.value, PROMPT_END);

    // if the programm ended well ( no interruptions or kill or stuff ... )
    } else {
        written = snprintf(prompt, sizeof(prompt), "%s [exit:%d]%s",
                           PROMPT_BASE, last_status.value, PROMPT_END);
    }

    // classic print as before 
    if (written > 0) {
        size_t len = strnlen(prompt, sizeof(prompt));
        (void)write(STDOUT_FILENO, prompt, len);
    }
}






/* 
- Description : Read the command line 
- Input parameters :
    char* buf   : buffer that contains what the user typed 
    size_t size : size of what has been written by the user 
- output parameters : 
    return a ssize_t , size of the bytes read 
*/
static ssize_t read_command(char* buf, size_t size) {
    /* bytes_read contains the size of what the user typed on the shell */
    ssize_t bytes_read = read(STDIN_FILENO, buf, size - 1);


    /* nothing has been written :c  */
    if (bytes_read <= 0) {
        return bytes_read;
    }

    buf[bytes_read] = '\0'; // add a '\0' at the end of each char because this is how char are 
    size_t len = strnlen(buf, (size_t)bytes_read); // pick up the size of whats have been typed on the shell 
   
    /*in case of carriage return */ 
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    }

    return bytes_read;
}





/*
- Description: Execute a simple command and return its termination info
- Input parameters  :
    const char* cmd    : char containing the command ( such as fortune or weather or ...)
- Output parameters : 
    exec_status_t res :  res is the status of the current process  
*/
static exec_status_t execute_simple_command(const char *cmd) {
    exec_status_t res = {0, 0, 0};
    int status = 0;
    
    pid_t pid = fork();

    // there has been a problem with the fork 
    if (pid < 0) {
        perror("fork");
        return res;
    }



    if (pid == 0) {
        //Child process: replace image with the requested command 
        execlp(cmd, cmd, (char *)NULL);
        perror("exec");
        _exit(EXIT_FAILURE);
    }

    // Parent process: wait for child and look at how it terminated 
    if (wait(&status) < 0) {
        perror("wait");
        return res;
    }

    // change the status of the current process 
    res.has_status = 1;

    
    if (WIFEXITED(status) ) {
        //if the process returning status exited via the exit() system call.
        res.is_signal = 0; // no more signal ;_; 
        res.value = WEXITSTATUS(status); // return the code of the son's process ended 
    } else if (WIFSIGNALED(status)) {
        res.is_signal = 1;
        res.value = WTERMSIG(status);
    }

    return res;
}


