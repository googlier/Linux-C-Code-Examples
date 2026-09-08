#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10
typedef struct {
    int value;
} Object;

Object* ObjectFactory(int value) {
    static Object objects[MAX_OBJECTS];
    static int count = 0;

    if (count >= MAX_OBJECTS) {
        printf("Too many objects\n");
        return NULL;
    }

    objects[count].value = value;
    return &objects[count++];
}

// Factory Method Pattern
Object* createObject(int value) {
    return ObjectFactory(value);
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;

    Object* obj = createObject(value);
    if (obj != NULL) {
        printf("Object created with value: %d\n", obj->value);
    }

    return 0;
}