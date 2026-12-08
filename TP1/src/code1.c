#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define WELCOME_MSG "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define PROMPT "enseash % "



static void display_welcome(void) {
    size_t len = strnlen(WELCOME_MSG, sizeof(WELCOME_MSG));
    (void)write(STDOUT_FILENO, WELCOME_MSG, len);
}



static void display_prompt(void) {
    size_t len = strnlen(PROMPT, sizeof(PROMPT));
    (void)write(STDOUT_FILENO, PROMPT, len);
}

int main(void) {
    display_welcome();
    display_prompt();
    return EXIT_SUCCESS;
}