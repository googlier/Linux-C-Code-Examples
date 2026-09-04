#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int data;
} Object;

static Object *objects[MAX_OBJECTS];
static int count = 0;

Object* createObject(int data) {
    if (count < MAX_OBJECTS) {
        Object *obj = (Object*) malloc(sizeof(Object));
        obj->data = data;
        objects[count++] = obj;
        return obj;
    }
    return NULL;
}

Object* getInstance(int data) {
    Object *instance = createObject(data);
    if (instance != NULL) {
        return instance;
    }
    return objects[rand() % count];
}

// Problem: Generate a random number and return the instance of an object with that number

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;

    Object *instance = getInstance(randomData);
    if (instance != NULL) {
        printf("Instance created with data: %d\n", instance->data);
    } else {
        printf("No instance created.\n");
    }

    // Free allocated memory
    for (int i = 0; i < count; i++) {
        free(objects[i]);
    }

    return 0;
}