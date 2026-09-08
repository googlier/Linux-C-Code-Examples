#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 100

typedef struct {
    char command[MAX_LINE_LENGTH];
} Command;

typedef struct {
    Command* commands;
    int size;
    int capacity;
} CommandList;

void init_command_list(CommandList* list) {
    list->commands = malloc(sizeof(Command) * 10);
    list->size = 0;
    list->capacity = 10;
}

void add_command(CommandList* list, const char* command) {
    if (list->size == list->capacity) {
        list->capacity *= 2;
        list->commands = realloc(list->commands, sizeof(Command) * list->capacity);
    }
    strcpy(list->commands[list->size].command, command);
    list->size++;
}

void free_command_list(CommandList* list) {
    free(list->commands);
    list->commands = NULL;
    list->size = 0;
    list->capacity = 0;
}

void execute_command_list(CommandList* list) {
    for (int i = 0; i < list->size; i++) {
        system(list->commands[i].command);
    }
}

int main() {
    CommandList list;
    init_command_list(&list);

    add_command(&list, "ls -l");
    add_command(&list, "echo 'Hello, World!'");
    add_command(&list, "date");

    execute_command_list(&list);

    free_command_list(&list);

    return 0;
}