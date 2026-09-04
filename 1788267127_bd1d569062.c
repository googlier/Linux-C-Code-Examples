#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5
static int object_count = 0;
static int *shared_objects[MAX_OBJECTS];

int* get_shared_object(int id) {
    if (id < 0 || id >= MAX_OBJECTS) {
        return NULL;
    }
    if (shared_objects[id] == NULL) {
        shared_objects[id] = (int*)malloc(sizeof(int));
        *shared_objects[id] = id * 100;
    }
    return shared_objects[id];
}

// Singleton Pattern End

int main() {
    srand(time(NULL));
    int random_id = rand() % MAX_OBJECTS;
    int* obj = get_shared_object(random_id);
    if (obj != NULL) {
        printf("Shared Object ID: %d, Value: %d\n", random_id, *obj);
    } else {
        printf("Invalid ID\n");
    }
    for (int i = 0; i < MAX_OBJECTS; i++) {
        if (shared_objects[i] != NULL) {
            free(shared_objects[i]);
        }
    }
    return 0;
}