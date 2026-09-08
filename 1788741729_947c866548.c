#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
    int used;
} Object;

Object object_pool[MAX_OBJECTS];

Object* get_object() {
    static int index = 0;
    if (index >= MAX_OBJECTS) {
        printf("No more objects available\n");
        return NULL;
    }
    object_pool[index].used = 1;
    return &object_pool[index++];
}

void release_object(Object* obj) {
    obj->used = 0;
}

// Problem: Generate and print a random number between 1 and 100

int main() {
    srand(time(NULL));
    int random_number = rand() % 100 + 1;
    
    printf("Random Number: %d\n", random_number);
    
    return 0;
}