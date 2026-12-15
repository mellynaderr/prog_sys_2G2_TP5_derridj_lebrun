#ifndef CODE4_H
#define CODE4_H

typedef struct {
    int has_status;
    int is_signal;
    int value;
} exec_status_t;

static void display_welcome(void); 
static void display_prompt(void); 
static ssize_t read_command(char* buf, size_t size); 
static void execute_simple_command(const char* cmd) ; 
static exec_status_t execute_simple_command(const char *cmd);
 
#endif
