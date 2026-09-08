#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton::getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Problem: Generate a random number between 1 and 100 and store it in a singleton instance
// Print the value of the singleton instance

int main() {
    srand(time(NULL));
    struct Singleton* singleton = Singleton::getInstance();
    printf("Random Number: %d\n", singleton->data);
    return 0;
}