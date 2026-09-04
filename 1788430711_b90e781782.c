#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(0));
    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();

    printf("Singleton Value: %d\n", s1->value);

    if (s1 == s2) {
        printf("Both instances are the same\n");
    } else {
        printf("Different instances\n");
    }

    free(s1);

    return 0;
}