#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include "code3.c"


int main(void) {

    char cmd[CMD_BUF_SIZE];
    display_welcome();

    while (1) {

        display_prompt();

        /* read what has been written by the user */
        ssize_t bytes_read = read_command(cmd, sizeof(cmd));

        // is there is any error while reading  : 
        if (bytes_read < 0) {
            perror("read");
            break;
        }


        // if ctrl shif + D  : 
        if (bytes_read == 0) {
            write(STDOUT_FILENO, BYE_MSG, strnlen(BYE_MSG, sizeof (BYE_MSG)));
            break;
        }

        // display the command ( it can be an exit)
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