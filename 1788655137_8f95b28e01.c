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

    if (s1 == s2) {
        printf("Singleton instance is working correctly. Value: %d\n", s1->value);
    } else {
        printf("Singleton instance is not working correctly.\n");
    }

    return 0;
}