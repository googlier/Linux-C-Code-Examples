#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

int getData(Singleton *s) {
    return s->data;
}

void setData(Singleton *s, int d) {
    s->data = d;
}

int main() {
    srand(time(NULL));
    Singleton *s1 = getInstance();
    printf("Initial Data: %d\n", getData(s1));

    Singleton *s2 = getInstance();
    printf("Data from s2: %d\n", getData(s2));

    setData(s1, 42);
    printf("Updated Data in s1: %d\n", getData(s1));
    printf("Data from s2 after s1 update: %d\n", getData(s2));

    return 0;
}