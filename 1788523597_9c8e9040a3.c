#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*get_data)(void);
} Singleton;

Singleton* instance = NULL;

int get_data(void) {
    return instance->data;
}

Singleton* get_instance(int new_data) {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = new_data;
        instance->get_data = get_data;
    }
    return instance;
}

// Problem: Generate a random number between 1 and 100 and return it using the Singleton design pattern

int main() {
    srand(time(0));
    int random_number = rand() % 100 + 1;

    Singleton* singleton = get_instance(random_number);
    printf("Random Number: %d\n", singleton->get_data());

    return 0;
}