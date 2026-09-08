#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int instance_count;
} Singleton;

Singleton* get_instance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance_count = 0;
    }
    return instance;
}

void increment_instance() {
    Singleton* instance = get_instance();
    if (instance->instance_count < MAX_INSTANCES) {
        instance->instance_count++;
    }
}

void decrement_instance() {
    Singleton* instance = get_instance();
    if (instance->instance_count > 0) {
        instance->instance_count--;
    }
}

int get_instance_count() {
    Singleton* instance = get_instance();
    return instance->instance_count;
}

// Problem: Generate a random number between 1 and 100 and increment a counter each time a number is generated
int main() {
    srand(time(NULL));
    increment_instance();
    int random_number = rand() % 100 + 1;
    printf("Random Number: %d\n", random_number);
    decrement_instance();
    return 0;
}