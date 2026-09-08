#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (Singleton::instance == NULL) {
        Singleton::instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        Singleton::instance->value = rand() % 100;
    }
    return Singleton::instance;
}

// Problem: Generate a random number and print it using the Singleton Design Pattern

int main() {
    srand(time(NULL));
    struct Singleton* singleton = getInstance();
    printf("Random value: %d\n", singleton->value);
    return 0;
}