


#include "code6.c"
int main(void) {
    char cmd[CMD_BUF_SIZE];
    exec_status_t last_status = {0, 0, 0, 0};

    display_welcome();

    while (1) {
        display_prompt(last_status);

        ssize_t bytes_read = read_command(cmd, sizeof(cmd));
        if (bytes_read < 0) {
            perror("read");
            break;
        }
        if (bytes_read == 0) {
            /* End of file (Ctrl+D) */
            (void)write(STDOUT_FILENO, BYE_MSG, strnlen(BYE_MSG, sizeof(BYE_MSG)));
            break;
        }

        if (strnlen(cmd, sizeof(cmd)) > 0) {
            if (strncmp(cmd, EXIT_CMD, sizeof(cmd)) == 0) {
                (void)write(STDOUT_FILENO, BYE_MSG, strnlen(BYE_MSG, sizeof(BYE_MSG)));
                break;
            }
            last_status = execute_complexe_command(cmd);
        }
    }

    return EXIT_SUCCESS;
}