#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct Singleton {
    int value;
} Singleton;

static Singleton* instances[MAX_OBJECTS] = { NULL };
static int instance_count = 0;

Singleton* get_instance(int value) {
    if (instance_count >= MAX_OBJECTS) {
        return NULL;
    }

    if (instances[instance_count] == NULL) {
        instances[instance_count] = (Singleton*)malloc(sizeof(Singleton));
        instances[instance_count]->value = value;
    }

    instance_count++;
    return instances[instance_count - 1];
}

void free_instances() {
    for (int i = 0; i < instance_count; i++) {
        free(instances[i]);
    }
}

// Random Programming Problem
// Generate a list of random integers and print the sum of the even numbers

#define LIST_SIZE 10

int main() {
    srand(time(NULL));
    int list[LIST_SIZE];
    int sum = 0;

    for (int i = 0; i < LIST_SIZE; i++) {
        list[i] = rand() % 100;
    }

    for (int i = 0; i < LIST_SIZE; i++) {
        if (list[i] % 2 == 0) {
            sum += list[i];
        }
    }

    printf("Sum of even numbers: %d\n", sum);

    free_instances();
    return 0;
}