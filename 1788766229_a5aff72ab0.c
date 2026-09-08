#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_OBJECTS 10

typedef struct {
    int data[MAX_OBJECTS];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.count == 0) {
        srand(time(NULL));
        for (int i = 0; i < MAX_OBJECTS; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.count = 1;
    }
    return &instance;
}

int getData(int index) {
    Singleton* instance = getInstance();
    if (index >= 0 && index < MAX_OBJECTS) {
        return instance->data[index];
    }
    return -1;
}

int main() {
    printf("Data from Singleton: %d\n", getData(0));
    printf("Data from Singleton: %d\n", getData(1));
    printf("Data from Singleton: %d\n", getData(2));
    return 0;
}