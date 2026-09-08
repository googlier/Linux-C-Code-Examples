#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100; // Random value between 0 and 99
    }
    return instance;
}

void useSingleton() {
    Singleton* s = getInstance();
    printf("Singleton value: %d\n", s->value);
}

int main() {
    srand(time(0));
    useSingleton();
    return 0;
}