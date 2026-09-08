#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

// Problem: Implement a function to generate a random number between 1 and 100

int generateRandomNumber() {
    return rand() % 100 + 1;
}

int main() {
    srand(time(0)); // Seed for random number generation
    struct Singleton* singleton = getInstance();
    singleton->data = generateRandomNumber();
    printf("Random number: %d\n", singleton->data);
    free(singleton);
    return 0;
}