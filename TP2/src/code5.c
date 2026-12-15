#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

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
    long elapsed_ms;
} exec_status_t;




/* Display the initial welcome  " Bienvenue dans le Shell ENSEA"*/
static void display_welcome(void) {
    size_t len = strnlen(WELCOME_MSG, sizeof(WELCOME_MSG));
    (void)write(STDOUT_FILENO, WELCOME_MSG, len);
}


/*
 - Description  : Display the shell prompt, including previous exit code or signal if available 
 - Input parameters : 
    last_status ( exec_status_t) is the status of the latest input displayed 
 - Output parameters  : ( actually nothing because its  a void) BUT display on the terminal the status of a signal or if 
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





/*!!!!!!! NEW  CODE !!!!!!! */

/* 
- Desctiption : Display the time in milliseconds between start and end
- Input parameters  :
    struct timespec start : start 
    struct timespec end   : stop 
- Output parameters : 
    long sec_diff : time 
 */
static long elapsed_ms_between(struct timespec start, struct timespec end) {
    long sec_diff = end.tv_sec - start.tv_sec;
    long nsec_diff = end.tv_nsec - start.tv_nsec;
    return sec_diff * 1000L + nsec_diff / 1000000L;
}




/* 
- Description : Read the command line 
- Input parameters :
    char* buf   : buffer that contains what the user typed 
    size_t size : size of what has been written by the user 
- output parameters : 
    return a ssize_t , size of the bytes read 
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
- Description: Execute a simple command and return its termination info
- Input parameters  :
    const char* cmd    : char containing the command ( such as fortune or weather or ...)
- Output parameters : 
    exec_status_t res :  res is the status of the current process  
*/
static exec_status_t execute_simple_command(const char *cmd) {
    exec_status_t res = {0, 0, 0, 0};
    struct timespec start = {0, 0};
    struct timespec end = {0, 0};
    int status = 0;

    if (clock_gettime(CLOCK_MONOTONIC, &start) < 0) {
        perror("clock_gettime");
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return res;
    }

    if (pid == 0) {
        /* Child process: replace image with the requested command */
        execlp(cmd, cmd, (char *)NULL);
        perror("exec");
        _exit(EXIT_FAILURE);
    }

    /* Parent process: wait for child and inspect how it terminated */
    if (wait(&status) < 0) {
        perror("wait");
        return res;
    }

    if (clock_gettime(CLOCK_MONOTONIC, &end) == 0) {
        res.elapsed_ms = elapsed_ms_between(start, end);
    }

    res.has_status = 1;
    if (WIFEXITED(status)) {
        res.is_signal = 0;
        res.value = WEXITSTATUS(status);
    } else if (WIFSIGNALED(status)) {
        res.is_signal = 1;
        res.value = WTERMSIG(status);
    }

    return res;
}