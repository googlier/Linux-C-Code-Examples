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
    srand(time(NULL));
    Singleton* s1 = getInstance();
    printf("Singleton Value: %d\n", s1->value);
    Singleton* s2 = getInstance();
    printf("Singleton Value: %d\n", s2->value);
    if (s1 == s2) {
        printf("Same instance\n");
    } else {
        printf("Different instances\n");
    }
    free(s1);
    return 0;
}