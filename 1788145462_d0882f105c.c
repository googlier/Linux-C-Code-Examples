#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

// Problem: Generate a random number between 1 and 100 and store it in the Singleton instance
int main() {
    srand(time(NULL));
    struct Singleton* singleton = getInstance();
    singleton->data = rand() % 100 + 1;
    printf("Random Number: %d\n", singleton->data);
    return 0;
}