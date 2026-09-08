#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
} Object;

Object* objectFactory(int id) {
    static Object objects[MAX_OBJECTS];
    static int count = 0;
    if (id >= 0 && id < MAX_OBJECTS) {
        objects[id].id = id;
        count++;
        return &objects[id];
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    int id = rand() % MAX_OBJECTS;
    Object* obj = objectFactory(id);

    if (obj != NULL) {
        printf("Object ID: %d\n", obj->id);
    } else {
        printf("Failed to create object\n");
    }

    return 0;
}