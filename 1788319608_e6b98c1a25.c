#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
} Object;

Object* ObjectFactory(int id) {
    static Object* objects[MAX_OBJECTS] = {NULL};
    static int count = 0;

    if (id >= 0 && id < MAX_OBJECTS && objects[id] == NULL) {
        objects[id] = (Object*)malloc(sizeof(Object));
        objects[id]->data = rand() % 100;
        count++;
    }

    if (count == MAX_OBJECTS) {
        printf("Maximum number of objects reached\n");
        exit(0);
    }

    return objects[id];
}

void DestroyObject(int id) {
    if (id >= 0 && id < MAX_OBJECTS) {
        free(ObjectFactory(id));
        ObjectFactory(id) = NULL;
    }
}

int main() {
    srand(time(NULL));

    Object* obj1 = ObjectFactory(0);
    Object* obj2 = ObjectFactory(1);

    printf("Object 1 data: %d\n", obj1->data);
    printf("Object 2 data: %d\n", obj2->data);

    DestroyObject(0);
    DestroyObject(1);

    return 0;
}