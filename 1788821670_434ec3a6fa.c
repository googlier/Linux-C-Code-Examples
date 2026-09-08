#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int randomData = rand() % SIZE;

    Singleton* singleton = getInstance(randomData);
    printf("Singleton data: %d\n", singleton->data);

    return 0;
}