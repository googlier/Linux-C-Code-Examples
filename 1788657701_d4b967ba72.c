#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
} Object;

Object* objectPool[MAX_OBJECTS];
int objectCount = 0;

Object* getObject() {
    if (objectCount < MAX_OBJECTS) {
        Object* obj = (Object*)malloc(sizeof(Object));
        obj->data = rand() % 100;
        objectPool[objectCount++] = obj;
        return obj;
    } else {
        return NULL;
    }
}

void freeObject(Object* obj) {
    free(obj);
    for (int i = 0; i < objectCount; i++) {
        if (objectPool[i] == obj) {
            objectPool[i] = objectPool[objectCount - 1];
            objectCount--;
            break;
        }
    }
}

int main() {
    srand(time(0));

    Object* obj1 = getObject();
    Object* obj2 = getObject();
    Object* obj3 = getObject();

    printf("Object 1 data: %d\n", obj1->data);
    printf("Object 2 data: %d\n", obj2->data);
    printf("Object 3 data: %d\n", obj3->data);

    freeObject(obj1);
    freeObject(obj2);
    freeObject(obj3);

    return 0;
}