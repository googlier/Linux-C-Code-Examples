#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
    int data;
} Object;

Object* object_pool[MAX_OBJECTS];
int object_index = 0;

Object* get_object() {
    if (object_index >= MAX_OBJECTS) {
        printf("No more objects available\n");
        return NULL;
    }
    object_index++;
    return &object_pool[object_index-1];
}

// Problem: Implement a function to generate a random number between 1 and 100 and store it in an object
void store_random_number() {
    srand(time(NULL));
    Object* obj = get_object();
    if (obj != NULL) {
        obj->id = object_index;
        obj->data = rand() % 100 + 1;
        printf("Object ID: %d, Random Number: %d\n", obj->id, obj->data);
    }
}

int main() {
    for (int i = 0; i < 5; i++) {
        store_random_number();
    }
    return 0;
}