#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
} Object;

Object* getObject(int id) {
    static Object objects[MAX_OBJECTS] = {0};
    static int count = 0;

    if (id >= MAX_OBJECTS) {
        return NULL;
    }

    if (objects[id].id == 0) {
        objects[id].id = id + 1;
        count++;
    }

    return &objects[id];
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        Object* obj = getObject(rand() % 20);
        if (obj) {
            printf("Object ID: %d\n", obj->id);
        } else {
            printf("Object not created\n");
        }
    }

    return 0;
}