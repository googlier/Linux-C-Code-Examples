#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance != NULL) {
            instance->data = rand() % 100;
            instance->instance = instance;
        }
    }
    return instance;
}

int main() {
    srand(time(0));
    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();
    if (s1 == s2) {
        printf("Data in Singleton instance: %d\n", s1->data);
    } else {
        printf("Error: Multiple instances created\n");
    }
    return 0;
}