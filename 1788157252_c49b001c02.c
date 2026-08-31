#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getSingletonInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100; // Random data initialization
    }
    return instance;
}

void displayData() {
    struct Singleton *singleton = getSingletonInstance();
    printf("Data: %d\n", singleton->data);
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    displayData();
    return 0;
}