#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10
typedef struct {
    int id;
} Object;

Object* objects[MAX_OBJECTS] = {NULL};

Object* getObject(int id) {
    for (int i = 0; i < MAX_OBJECTS; i++) {
        if (objects[i] && objects[i]->id == id) {
            return objects[i];
        }
    }
    return NULL;
}

Object* createObject(int id) {
    for (int i = 0; i < MAX_OBJECTS; i++) {
        if (!objects[i]) {
            objects[i] = (Object*)malloc(sizeof(Object));
            objects[i]->id = id;
            return objects[i];
        }
    }
    return NULL;
}

void destroyObject(int id) {
    for (int i = 0; i < MAX_OBJECTS; i++) {
        if (objects[i] && objects[i]->id == id) {
            free(objects[i]);
            objects[i] = NULL;
            return;
        }
    }
}

int main() {
    srand(time(NULL));
    int id = rand() % 100;

    Object* obj = getObject(id);
    if (obj) {
        printf("Object with ID %d already exists\n", id);
    } else {
        obj = createObject(id);
        if (obj) {
            printf("Object with ID %d created\n", id);
        } else {
            printf("Failed to create object with ID %d\n", id);
        }
    }

    obj = getObject(id);
    if (obj) {
        printf("Object with ID %d retrieved\n", id);
    } else {
        printf("Failed to retrieve object with ID %d\n", id);
    }

    destroyObject(id);
    obj = getObject(id);
    if (obj) {
        printf("Object with ID %d still exists\n", id);
    } else {
        printf("Object with ID %d destroyed\n", id);
    }

    return 0;
}