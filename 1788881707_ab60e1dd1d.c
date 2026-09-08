#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

struct Singleton {
    int data;
    struct Singleton* instance;
};

struct Singleton* getInstance(int data) {
    static struct Singleton* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(struct Singleton));
        instance->data = data;
        instance->instance = NULL;
    }
    return instance;
}

// Problem: Generate a random number between 1 and 100 and store it in the singleton instance

int main() {
    srand(time(NULL));
    int random_number = rand() % 100 + 1;
    struct Singleton* singleton = getInstance(random_number);
    printf("Singleton data: %d\n", singleton->data);
    return 0;
}