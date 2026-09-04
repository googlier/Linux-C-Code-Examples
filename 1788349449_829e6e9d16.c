#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
} Object;

Object* object_pool[MAX_OBJECTS];
int object_count = 0;

Object* get_object() {
    if (object_count >= MAX_OBJECTS) {
        printf("Object pool is full\n");
        return NULL;
    }
    Object* obj = malloc(sizeof(Object));
    obj->data = rand() % 100;
    object_pool[object_count++] = obj;
    return obj;
}

void free_object(Object* obj) {
    for (int i = 0; i < object_count; i++) {
        if (object_pool[i] == obj) {
            free(obj);
            object_pool[i] = NULL;
            object_count--;
            return;
        }
    }
    printf("Object not found in pool\n");
}

// Problem: Generate 5 random numbers and store them in an array using the Singleton Pattern for object management

int main() {
    srand(time(NULL));
    Object* obj;
    int numbers[5];

    for (int i = 0; i < 5; i++) {
        obj = get_object();
        if (obj) {
            numbers[i] = obj->data;
        }
    }

    printf("Generated numbers: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    for (int i = 0; i < object_count; i++) {
        free_object(object_pool[i]);
    }

    return 0;
}