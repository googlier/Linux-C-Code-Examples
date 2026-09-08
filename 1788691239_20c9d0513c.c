#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*get_data)(void);
} Singleton;

Singleton* singleton_instance = NULL;

int get_data(void) {
    return singleton_instance->data;
}

Singleton* get_singleton_instance(int initial_data) {
    if (singleton_instance == NULL) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        singleton_instance->data = initial_data;
        singleton_instance->get_data = get_data;
    }
    return singleton_instance;
}

// Problem: Generate a random number between 1 and 100 and store it in a Singleton instance.
int main() {
    srand(time(NULL));
    int random_number = rand() % 100 + 1;
    Singleton* instance = get_singleton_instance(random_number);
    printf("Random number in Singleton instance: %d\n", instance->get_data());
    return 0;
}