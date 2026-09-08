#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
} Singleton;

static Singleton* instances[MAX_OBJECTS] = { NULL };
static int instance_count = 0;

Singleton* Singleton_getInstance(int id) {
    if (instance_count < MAX_OBJECTS) {
        instances[instance_count++] = (Singleton*)malloc(sizeof(Singleton));
        instances[instance_count - 1]->id = id;
    }
    return instances[id];
}

void Singleton_freeAll() {
    for (int i = 0; i < instance_count; i++) {
        free(instances[i]);
    }
    instance_count = 0;
}

// Problem: Generate and print random numbers between 1 and 100, ensuring no duplicates using Singleton

int main() {
    srand(time(NULL));
    int randomNumbers[100];
    int count = 0;

    while (count < 100) {
        int num = rand() % 100 + 1;
        if (Singleton_getInstance(num) == NULL) {
            randomNumbers[count++] = num;
            Singleton_getInstance(num);
        }
    }

    for (int i = 0; i < 100; i++) {
        printf("%d ", randomNumbers[i]);
    }

    Singleton_freeAll();

    return 0;
}