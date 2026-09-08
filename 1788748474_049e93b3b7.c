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
        for (int i = 0; i < MAX_OBJECTS; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.count++;
    }
    return &instance;
}

int getObjectData(int index) {
    Singleton* instance = getInstance();
    if (index >= 0 && index < MAX_OBJECTS) {
        return instance->data[index];
    }
    return -1;
}

int main() {
    srand(time(0));
    int index = rand() % MAX_OBJECTS;
    int value = getObjectData(index);
    printf("Value at index %d: %d\n", index, value);
    return 0;
}