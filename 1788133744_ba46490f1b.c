```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
} Object;

static Object* objects[MAX_OBJECTS];
static int count = 0;

Object* get_object(int id) {
    if (id >= MAX_OBJECTS) return NULL;
    if (objects[id] == NULL) {
        objects[id] = (Object*)malloc(sizeof(Object));
        if (objects[id] == NULL) return NULL;
        objects[id]->data = rand() % 100;
        count++;
    }
    return objects[id];
}

void destroy_objects() {
    for (int i = 0; i < count; i++) {
        if (objects[i] != NULL) {
            free(objects[i]);
        }
    }
    count = 0;
}

// Problem: Generate a random number between 1 and 100 and find its factors

int main() {
    srand(time(NULL));
    int number = rand() % 100 + 1;
    printf("Number: %d\n", number);

    for (int i = 1; i <= number; i++) {
        if (number % i == 0) {
            printf("Factor: %d\n", i);
        }
    }

    // Using Singleton Design Pattern to demonstrate
    Object* obj = get_object(0);
    if (obj != NULL) {
        printf("Singleton Object Data: %d\n", obj->data);
    }

    destroy_objects();

    return 0;
}
```