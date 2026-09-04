#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

static Singleton* instances[MAX_INSTANCES] = { NULL };
static int instance_count = 0;

Singleton* get_singleton_instance(int value) {
    if (instance_count >= MAX_INSTANCES) {
        return NULL;  // Limit reached
    }
    if (instances[instance_count] == NULL) {
        instances[instance_count] = (Singleton*)malloc(sizeof(Singleton));
        if (instances[instance_count] == NULL) {
            return NULL;  // Memory allocation failed
        }
    }
    instances[instance_count]->value = value;
    instance_count++;
    return instances[instance_count - 1];
}

// Problem: Implement a function that generates a random number between 1 and 100 using a Singleton pattern.

int generate_random_number() {
    static int initialized = 0;
    if (!initialized) {
        srand(time(NULL));
        initialized = 1;
    }
    Singleton* instance = get_singleton_instance(rand() % 100 + 1);
    return instance->value;
}

int main() {
    printf("Random Number: %d\n", generate_random_number());
    return 0;
}