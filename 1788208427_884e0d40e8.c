#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int data;
} Object;

Object* objects[MAX_OBJECTS];

Object* getInstance(int id) {
    if (id >= 0 && id < MAX_OBJECTS && objects[id] == NULL) {
        objects[id] = (Object*)malloc(sizeof(Object));
        objects[id]->data = id;
    }
    return objects[id];
}

void freeInstance(int id) {
    if (id >= 0 && id < MAX_OBJECTS && objects[id] != NULL) {
        free(objects[id]);
        objects[id] = NULL;
    }
}

void printData(int id) {
    Object* obj = getInstance(id);
    if (obj != NULL) {
        printf("Data: %d\n", obj->data);
    } else {
        printf("Object not found\n");
    }
}

int main() {
    srand(time(NULL));

    int id = rand() % MAX_OBJECTS;
    printData(id);

    freeInstance(id);

    return 0;
}