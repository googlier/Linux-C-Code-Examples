#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10
typedef struct {
    int data;
} Object;

Object* objects[MAX_OBJECTS];
int object_count = 0;

Object* getObject(int data) {
    for (int i = 0; i < object_count; i++) {
        if (objects[i]->data == data) {
            return objects[i];
        }
    }
    if (object_count < MAX_OBJECTS) {
        objects[object_count] = (Object*)malloc(sizeof(Object));
        objects[object_count]->data = data;
        object_count++;
        return objects[object_count - 1];
    }
    return NULL;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)(int);
} Factory;

void createObject(int data) {
    Object* obj = getObject(data);
    if (obj) {
        printf("Object with data %d already exists\n", data);
    } else {
        printf("Object with data %d created\n", data);
    }
}

Factory factory = {createObject};

int main() {
    srand(time(NULL));
    int num_objects = rand() % 15 + 5; // Random number of objects between 5 and 19

    for (int i = 0; i < num_objects; i++) {
        int data = rand() % 100; // Random data between 0 and 99
        factory.create(data);
    }

    return 0;
}