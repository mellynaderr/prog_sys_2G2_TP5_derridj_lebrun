#ifndef CODE2_H
#define CODE2_H

static void display_welcome(void); 
static void display_prompt(void); 
static ssize_t read_command(char* buf, size_t size); 
static void execute_simple_command(const char* cmd) ; 
#endif

