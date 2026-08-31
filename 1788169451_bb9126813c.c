#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = instance;
        instance->value = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0));
    Singleton *s1 = getInstance();
    Singleton *s2 = getInstance();
    printf("Value of singleton: %d\n", s1->value);
    if (s1 == s2) {
        printf("Both pointers point to the same instance\n");
    }
    return 0;
}