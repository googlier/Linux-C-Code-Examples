#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton {
    int value;
} *singleton_instance = NULL;

struct Singleton* getSingleton() {
    if (singleton_instance == NULL) {
        singleton_instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        singleton_instance->value = rand() % 100;
    }
    return singleton_instance;
}

int main() {
    srand(time(0));
    struct Singleton *instance = getSingleton();
    printf("Singleton Value: %d\n", instance->value);
    return 0;
}