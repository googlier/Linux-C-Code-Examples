#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
static struct Singleton {
    int value;
    struct Singleton *instance;
} *singleton_instance = NULL;

struct Singleton* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        singleton_instance->value = rand() % 100;
        singleton_instance->instance = singleton_instance;
    }
    return singleton_instance;
}

// Problem: Generate a random number and store it in the singleton instance
int main() {
    srand(time(NULL));
    struct Singleton *singleton = get_singleton_instance();
    printf("Random Value: %d\n", singleton->value);
    return 0;
}