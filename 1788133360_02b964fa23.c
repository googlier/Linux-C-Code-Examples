```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_OBJECTS 10

typedef struct {
    int value;
} Object;

Object* getObject(int id) {
    static Object* objects[MAX_OBJECTS] = {NULL};
    if (id < 0 || id >= MAX_OBJECTS) {
        return NULL;
    }
    if (objects[id] == NULL) {
        objects[id] = (Object*)malloc(sizeof(Object));
        objects[id]->value = rand() % 100;
    }
    return objects[id];
}

void freeObjects() {
    for (int i = 0; i < MAX_OBJECTS; i++) {
        if (objects[i] != NULL) {
            free(objects[i]);
        }
    }
}

int main() {
    srand(time(NULL));

    Object* obj1 = getObject(0);
    Object* obj2 = getObject(0);

    printf("Object 1 value: %d\n", obj1->value);
    printf("Object 2 value: %d\n", obj2->value);

    if (obj1 == obj2) {
        printf("Same object\n");
    } else {
        printf("Different objects\n");
    }

    freeObjects();

    return 0;
}
```