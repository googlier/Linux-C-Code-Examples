#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = instance;
        srand(time(NULL));
        instance->data = rand() % 100;
    }
    return instance;
}

void useSingleton() {
    Singleton* s = getInstance();
    printf("Singleton Data: %d\n", s->data);
}

int main() {
    useSingleton();
    return 0;
}