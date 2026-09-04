#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;
    Singleton *s1 = getInstance(data);
    Singleton *s2 = getInstance(0);
    printf("Data in Singleton instance: %d\n", s1->data);
    printf("s1 == s2: %s\n", (s1 == s2) ? "true" : "false");
    return 0;
}