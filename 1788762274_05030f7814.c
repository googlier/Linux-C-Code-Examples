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
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Singleton *s1 = getInstance();
    Singleton *s2 = getInstance();
    printf("Value in s1: %d\n", s1->value);
    printf("Value in s2: %d\n", s2->value);
    if (s1 == s2) {
        printf("s1 and s2 are the same instance\n");
    } else {
        printf("s1 and s2 are different instances\n");
    }
    return 0;
}