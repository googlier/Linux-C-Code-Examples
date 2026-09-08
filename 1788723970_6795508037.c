#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
    int isUsed;
} Object;

Object objects[MAX_OBJECTS];

Object* getObject(int id) {
    if (id >= 0 && id < MAX_OBJECTS) {
        if (!objects[id].isUsed) {
            objects[id].isUsed = 1;
            return &objects[id];
        }
    }
    return NULL;
}

void releaseObject(Object* obj) {
    if (obj != NULL && obj >= objects && obj < objects + MAX_OBJECTS) {
        obj->isUsed = 0;
    }
}

// Problem: Implement a simple object pool pattern using the singleton design pattern
int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_OBJECTS; i++) {
        objects[i].data = rand() % 100;
        objects[i].isUsed = 0;
    }

    for (int i = 0; i < MAX_OBJECTS * 2; i++) {
        int id = rand() % MAX_OBJECTS;
        Object* obj = getObject(id);
        if (obj != NULL) {
            printf("Using object with data: %d\n", obj->data);
            releaseObject(obj);
        } else {
            printf("No available object\n");
        }
    }

    return 0;
}