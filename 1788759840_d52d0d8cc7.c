#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 10
static int object_count = 0;
static void* object[MAX_OBJECTS];

void* create_object(size_t size) {
    if (object_count >= MAX_OBJECTS) {
        return NULL;
    }
    object[object_count++] = malloc(size);
    return object[object_count - 1];
}

void destroy_object(void* obj) {
    for (int i = 0; i < object_count; i++) {
        if (object[i] == obj) {
            free(obj);
            object[i] = NULL;
            for (int j = i; j < object_count - 1; j++) {
                object[j] = object[j + 1];
            }
            object_count--;
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    int num_objects = rand() % 5 + 1;
    printf("Creating %d objects\n", num_objects);

    for (int i = 0; i < num_objects; i++) {
        void* obj = create_object(sizeof(int));
        if (obj) {
            printf("Object %d created\n", i);
        } else {
            printf("Failed to create object %d\n", i);
        }
    }

    printf("Destroying all objects\n");
    for (int i = 0; i < object_count; i++) {
        destroy_object(object[i]);
    }

    printf("All objects destroyed\n");
    return 0;
}