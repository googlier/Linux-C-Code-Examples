#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
    int used;
} Object;

Object objects[MAX_OBJECTS];

Object* getInstance(int id) {
    if (id < 0 || id >= MAX_OBJECTS) return NULL;
    if (!objects[id].used) {
        objects[id].data = rand() % 100;
        objects[id].used = 1;
    }
    return &objects[id];
}

void releaseInstance(int id) {
    if (id >= 0 && id < MAX_OBJECTS) {
        objects[id].used = 0;
    }
}

int main() {
    srand(time(NULL));

    int ids[MAX_OBJECTS];
    for (int i = 0; i < MAX_OBJECTS; i++) {
        ids[i] = rand() % MAX_OBJECTS;
    }

    for (int i = 0; i < MAX_OBJECTS; i++) {
        Object* obj = getInstance(ids[i]);
        if (obj) {
            printf("Object ID %d: Data = %d\n", ids[i], obj->data);
        }
    }

    for (int i = 0; i < MAX_OBJECTS; i++) {
        releaseInstance(ids[i]);
    }

    return 0;
}