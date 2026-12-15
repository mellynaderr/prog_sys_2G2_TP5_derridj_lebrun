#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "code1.h"
#define WELCOME_MSG "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define PROMPT "enseash % "



/* Description :
-Display the initial welcome  " Bienvenue dans le Shell ENSEA"
*/
static void display_welcome(void) {
    size_t len = strnlen(WELCOME_MSG, sizeof(WELCOME_MSG));
    (void)write(STDOUT_FILENO, WELCOME_MSG, len);
}


/*
-Description : Display the prompt 
- Input parameters : nothing /tableflip/ 
- Output parameters : nothing /tablflip/ BUT this fonction write on the shell the prompt that has been played such as enseash % 
*/
static void display_prompt(void) {
    size_t len = strnlen(PROMPT, sizeof(PROMPT));

    // write on the shell PROMPT ( enseash% )
    (void)write(STDOUT_FILENO, PROMPT, len);
}