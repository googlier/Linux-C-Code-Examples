#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* singleton_instance = NULL;
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

int* get_singleton_instance() {
    pthread_mutex_lock(&mutex);
    if (singleton_instance == NULL) {
        singleton_instance = (int*)malloc(sizeof(int));
        *singleton_instance = rand() % 100;
    }
    pthread_mutex_unlock(&mutex);
    return singleton_instance;
}

// Command Design Pattern
typedef void (*command_func_t)(void);

typedef struct command {
    command_func_t func;
} command_t;

void execute_command(command_t* cmd) {
    if (cmd != NULL && cmd->func != NULL) {
        cmd->func();
    }
}

void print_random_number() {
    printf("Random Number: %d\n", *get_singleton_instance());
}

int main() {
    srand(time(NULL));

    command_t commands[3];
    commands[0].func = print_random_number;
    commands[1].func = print_random_number;
    commands[2].func = print_random_number;

    for (int i = 0; i < 3; i++) {
        execute_command(&commands[i]);
    }

    return 0;
}