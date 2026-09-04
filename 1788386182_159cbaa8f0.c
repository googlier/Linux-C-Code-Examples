#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

// Singleton instance
static struct Singleton* instance = NULL;

// Singleton structure
struct Singleton {
    int data;
};

// Singleton constructor
struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            exit(1);
        }
        instance->data = rand() % 100;
    }
    return instance;
}

// Function to demonstrate usage of Singleton
void useSingleton() {
    struct Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    useSingleton();
    return 0;
}