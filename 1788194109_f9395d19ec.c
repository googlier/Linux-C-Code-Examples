#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Singleton* singleton1 = getInstance();
    Singleton* singleton2 = getInstance();
    printf("Value from singleton1: %d\n", singleton1->value);
    printf("Value from singleton2: %d\n", singleton2->value);
    printf("Are both instances the same? %s\n", singleton1 == singleton2 ? "Yes" : "No");
    free(singleton1);
    return 0;
}