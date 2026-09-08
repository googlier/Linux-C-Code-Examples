#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = rand();
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Singleton* singleton1 = getInstance();
    Singleton* singleton2 = getInstance();

    printf("Singleton instance 1: %d\n", singleton1->instance);
    printf("Singleton instance 2: %d\n", singleton2->instance);

    if (singleton1 == singleton2) {
        printf("Both instances are the same\n");
    } else {
        printf("Different instances\n");
    }

    free(singleton1);
    return 0;
}