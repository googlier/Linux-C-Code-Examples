#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

// Problem: Generate a random number and print it using a Singleton instance

int main() {
    srand(time(0));
    int randomNumber = rand() % 100;
    Singleton* singletonInstance = getInstance();
    singletonInstance->data = randomNumber;
    printf("Random Number: %d\n", singletonInstance->data);
    return 0;
}