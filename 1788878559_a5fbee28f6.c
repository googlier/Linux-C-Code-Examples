#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10
typedef struct {
    int id;
    char* name;
} Object;

Object* object_pool[MAX_OBJECTS];
int pool_index = 0;

Object* getObject(int id, const char* name) {
    for (int i = 0; i < pool_index; i++) {
        if (object_pool[i]->id == id && strcmp(object_pool[i]->name, name) == 0) {
            return object_pool[i];
        }
    }
    if (pool_index < MAX_OBJECTS) {
        object_pool[pool_index] = (Object*)malloc(sizeof(Object));
        object_pool[pool_index]->id = id;
        object_pool[pool_index]->name = strdup(name);
        return object_pool[pool_index++];
    }
    return NULL;
}

void freeAllObjects() {
    for (int i = 0; i < pool_index; i++) {
        free(object_pool[i]->name);
        free(object_pool[i]);
    }
    pool_index = 0;
}

// Problem: Generate a random number between 1 and 100 and print it
int main() {
    srand(time(NULL));
    int random_number = rand() % 100 + 1;
    printf("Random number between 1 and 100: %d\n", random_number);
    return 0;
}