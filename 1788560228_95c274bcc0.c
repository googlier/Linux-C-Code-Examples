#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

void printData(Singleton *s) {
    printf("Data: %d\n", s->data);
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;
    Singleton *s = getInstance(randomData);
    printData(s);
    return 0;
}