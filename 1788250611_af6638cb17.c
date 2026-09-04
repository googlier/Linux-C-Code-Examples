#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

void deleteInstance() {
    Singleton* instance = getInstance(0);
    free(instance);
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    Singleton* singleton = getInstance(randomValue);
    printf("Singleton data: %d\n", singleton->data);

    deleteInstance();
    return 0;
}