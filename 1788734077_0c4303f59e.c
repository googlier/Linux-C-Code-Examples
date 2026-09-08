#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
} SingletonObject;

SingletonObject* getInstance(int index) {
    static SingletonObject objects[MAX_OBJECTS] = {{0}};
    if (index < 0 || index >= MAX_OBJECTS) return NULL;
    return &objects[index];
}

int main() {
    srand(time(NULL));
    int index = rand() % MAX_OBJECTS;
    SingletonObject* obj = getInstance(index);
    if (obj) {
        obj->data = rand();
        printf("Data for object at index %d: %d\n", index, obj->data);
    } else {
        printf("Invalid index\n");
    }
    return 0;
}