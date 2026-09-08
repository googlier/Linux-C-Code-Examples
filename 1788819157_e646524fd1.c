#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5
typedef struct {
    int value;
    int used;
} SingletonObject;

SingletonObject* singleton_objects[MAX_OBJECTS] = {NULL};
int object_count = 0;

SingletonObject* getSingletonObject() {
    if (object_count >= MAX_OBJECTS) {
        printf("Maximum objects reached!\n");
        return NULL;
    }
    if (singleton_objects[object_count] == NULL) {
        singleton_objects[object_count] = (SingletonObject*)malloc(sizeof(SingletonObject));
        singleton_objects[object_count]->value = rand() % 100;
        singleton_objects[object_count]->used = 1;
    }
    object_count++;
    return singleton_objects[object_count - 1];
}

// Problem: Generate a random integer between 1 and 100 and store it in a singleton object
int main() {
    srand(time(NULL));
    SingletonObject* obj = getSingletonObject();
    if (obj != NULL) {
        printf("Random value in singleton object: %d\n", obj->value);
    }
    return 0;
}