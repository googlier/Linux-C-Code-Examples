#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_OBJECTS];
    static int count = 0;
    if (count < MAX_OBJECTS) {
        instances[count].id = count;
        instances[count].data = rand() % 100;
        count++;
    }
    return instances;
}

void printSingletonData() {
    Singleton* instance = getInstance();
    printf("Singleton ID: %d, Data: %d\n", instance->id, instance->data);
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        printSingletonData();
    }
    return 0;
}