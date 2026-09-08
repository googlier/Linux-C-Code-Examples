#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*get_data)(void);
    void (*set_data)(int);
} Singleton;

Singleton* instance = NULL;

Singleton* get_instance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->get_data = &get_data;
        instance->set_data = &set_data;
    }
    return instance;
}

int get_data() {
    return instance->data;
}

void set_data(int value) {
    instance->data = value;
}

// Problem: Generate a random number between 1 and 100 and print it
int main() {
    srand(time(NULL));
    int random_number = rand() % 100 + 1;
    printf("Random number: %d\n", random_number);
    return 0;
}