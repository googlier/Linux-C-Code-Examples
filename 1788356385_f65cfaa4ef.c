#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
} SingletonObject;

SingletonObject* singletonObjects[MAX_OBJECTS];
int objectCount = 0;

SingletonObject* SingletonGetInstance(int id) {
    for (int i = 0; i < objectCount; i++) {
        if (singletonObjects[i]->id == id) {
            return singletonObjects[i];
        }
    }
    if (objectCount < MAX_OBJECTS) {
        SingletonObject* newObj = (SingletonObject*)malloc(sizeof(SingletonObject));
        newObj->id = id;
        singletonObjects[objectCount++] = newObj;
        return newObj;
    }
    return NULL;
}

int main() {
    srand(time(0));

    // Randomly create and get instances
    for (int i = 0; i < 15; i++) {
        int id = rand() % 100;
        SingletonObject* obj = SingletonGetInstance(id);
        if (obj != NULL) {
            printf("Instance with ID %d already exists\n", id);
        } else {
            printf("Failed to get instance with ID %d\n", id);
        }
    }

    // Clean up
    for (int i = 0; i < objectCount; i++) {
        free(singletonObjects[i]);
    }

    return 0;
}