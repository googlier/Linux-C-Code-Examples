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
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        instance->data = rand() % 100; // Initialize with a random number
    }
    return instance;
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    struct Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    return 0;
}