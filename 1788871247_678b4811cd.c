#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 100

typedef struct {
    int data;
    int used;
} Object;

Object objectPool[MAX_OBJECTS];

Object* getObject(int value) {
    for (int i = 0; i < MAX_OBJECTS; i++) {
        if (!objectPool[i].used) {
            objectPool[i].data = value;
            objectPool[i].used = 1;
            return &objectPool[i];
        }
    }
    return NULL;
}

void releaseObject(Object* obj) {
    obj->used = 0;
}

// Problem: Generate a random number and use a singleton pattern to get an object from a pool with the value of the random number

int main() {
    srand(time(0));

    int randomNumber = rand() % 100;

    Object* myObject = getObject(randomNumber);
    if (myObject != NULL) {
        printf("Object with value %d retrieved\n", myObject->data);
        releaseObject(myObject);
    } else {
        printf("No available object in pool\n");
    }

    return 0;
}