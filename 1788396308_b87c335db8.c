#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_BUFFER_SIZE 1024

typedef struct {
    char buffer[MAX_BUFFER_SIZE];
    int length;
    int max_length;
} Singleton;

Singleton* singleton_instance = NULL;

Singleton* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        singleton_instance->length = 0;
        singleton_instance->max_length = MAX_BUFFER_SIZE;
    }
    return singleton_instance;
}

void add_to_buffer(char* data, int data_length) {
    Singleton* instance = get_singleton_instance();
    if (instance->length + data_length > instance->max_length) {
        printf("Buffer overflow!\n");
        return;
    }
    strncpy(instance->buffer + instance->length, data, data_length);
    instance->length += data_length;
}

void print_buffer() {
    Singleton* instance = get_singleton_instance();
    printf("Buffer content: %.*s\n", instance->length, instance->buffer);
}

int main() {
    srand(time(NULL));

    add_to_buffer("Hello, ", 7);
    add_to_buffer("world! ", 7);
    add_to_buffer("Today is ", 11);
    add_to_buffer("a good day.\n", 11);

    print_buffer();

    return 0;
}