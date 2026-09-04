#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void destroyInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Generate a random number and store it in a Singleton object.
// Each time getInstance is called, return the same number.

int main() {
    srand(time(NULL));
    struct Singleton* s = getInstance();
    printf("Random number: %d\n", s->data);
    destroyInstance();
    return 0;
}