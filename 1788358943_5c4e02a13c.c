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
        instance->data = rand() % 100; // Initialize with a random number
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    struct Singleton* s1 = getInstance();
    printf("Singleton data: %d\n", s1->data);

    struct Singleton* s2 = getInstance();
    printf("Singleton data (should be the same): %d\n", s2->data);

    freeInstance();
    return 0;
}