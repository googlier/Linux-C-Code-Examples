#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 100

typedef struct {
    int data;
    int used;
} SingletonObject;

SingletonObject objects[MAX_OBJECTS];
int object_count = 0;

SingletonObject* getSingletonObject(int id) {
    if (id < 0 || id >= MAX_OBJECTS) return NULL;
    if (objects[id].used == 0) {
        objects[id].data = rand() % 100;
        objects[id].used = 1;
        object_count++;
    }
    return &objects[id];
}

void printSingletonData(int id) {
    SingletonObject* obj = getSingletonObject(id);
    if (obj != NULL) {
        printf("Object %d: Data = %d\n", id, obj->data);
    } else {
        printf("Invalid object ID\n");
    }
}

int main() {
    srand(time(NULL));

    printSingletonData(0);
    printSingletonData(0);
    printSingletonData(1);
    printSingletonData(1);
    printSingletonData(2);

    printf("Total unique objects: %d\n", object_count);

    return 0;
}