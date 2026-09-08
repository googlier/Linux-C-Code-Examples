#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
    int value;
} Object;

Object* ObjectManager[MAX_OBJECTS];
int objectCount = 0;

Object* getObject(int id) {
    for (int i = 0; i < objectCount; i++) {
        if (ObjectManager[i]->id == id) {
            return ObjectManager[i];
        }
    }
    if (objectCount < MAX_OBJECTS) {
        ObjectManager[objectCount] = (Object*)malloc(sizeof(Object));
        ObjectManager[objectCount]->id = id;
        ObjectManager[objectCount]->value = rand() % 100;
        objectCount++;
        return ObjectManager[objectCount - 1];
    }
    return NULL;
}

void releaseAllObjects() {
    for (int i = 0; i < objectCount; i++) {
        free(ObjectManager[i]);
    }
    objectCount = 0;
}

int main() {
    srand(time(NULL));

    Object* obj1 = getObject(1);
    Object* obj2 = getObject(1);
    Object* obj3 = getObject(2);

    printf("Object 1 Value: %d\n", obj1->value);
    printf("Object 2 Value: %d\n", obj2->value);
    printf("Object 3 Value: %d\n", obj3->value);

    releaseAllObjects();

    return 0;
}