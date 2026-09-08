#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
    int instance_count;
} Singleton;

Singleton* get_instance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL && instance_count < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance_count = 1;
    } else {
        instance->data = data;
        instance->instance_count++;
    }
    return instance;
}

// Problem: Implement a function to generate a random number between 1 and 100 and store it in a Singleton instance.

int main() {
    srand(time(0));
    int random_number = rand() % 100 + 1;
    Singleton* singleton = get_instance(random_number);
    printf("Random Number: %d\n", singleton->data);
    return 0;
}