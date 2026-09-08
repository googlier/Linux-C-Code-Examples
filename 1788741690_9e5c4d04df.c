#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data[MAX_OBJECTS];
    int count;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        for (int i = 0; i < MAX_OBJECTS; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.count = MAX_OBJECTS;
        initialized = 1;
    }
    return &instance;
}

void displayData() {
    Singleton* instance = getSingletonInstance();
    printf("Data: ");
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    displayData();
    return 0;
}