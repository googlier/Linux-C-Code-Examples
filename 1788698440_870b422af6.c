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
    }
    return instance;
}

int main() {
    srand(time(0));
    Singleton *s1 = getInstance();
    Singleton *s2 = getInstance();

    printf("Singleton Value: %d\n", s1->value);
    printf("Singleton Instance Check: %s\n", (s1 == s2) ? "Same" : "Different");

    return 0;
}