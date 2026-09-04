#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_OBJECTS 5

typedef struct {
    int data;
} Object;

Object* objectPool[MAX_OBJECTS] = {NULL};

Object* getObject(int data) {
    static int index = 0;
    if (objectPool[index] == NULL) {
        objectPool[index] = (Object*)malloc(sizeof(Object));
        objectPool[index]->data = data;
    }
    return objectPool[index];
}

void releaseObject(Object* obj) {
    int index = 0;
    while (index < MAX_OBJECTS && objectPool[index] != obj) {
        index++;
    }
    if (index < MAX_OBJECTS) {
        objectPool[index] = NULL;
    }
}

int main() {
    srand(time(0));

    for (int i = 0; i < 10; i++) {
        int data = rand() % 100;
        Object* obj = getObject(data);
        printf("Object with data %d retrieved\n", obj->data);
        releaseObject(obj);
    }

    return 0;
}