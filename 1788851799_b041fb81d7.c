#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(0));
    Singleton *s1 = getInstance();
    Singleton *s2 = getInstance();
    printf("Value in Singleton instance: %d\n", s1->value);
    printf("Address of s1: %p\n", (void*)s1);
    printf("Address of s2: %p\n", (void*)s2);
    return 0;
}