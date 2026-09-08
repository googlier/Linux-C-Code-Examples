#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int data;
} Singleton;

static Singleton* objects[MAX_OBJECTS] = {NULL};
static int count = 0;

Singleton* getInstance(int data) {
    if (count < MAX_OBJECTS) {
        if (objects[count] == NULL) {
            objects[count] = (Singleton*)malloc(sizeof(Singleton));
        }
        objects[count]->data = data;
        count++;
        return objects[count - 1];
    }
    return NULL;
}

void freeInstances() {
    for (int i = 0; i < count; i++) {
        free(objects[i]);
    }
    count = 0;
}

int main() {
    srand(time(NULL));

    int randomData = rand() % 100;
    Singleton* instance = getInstance(randomData);

    if (instance != NULL) {
        printf("Singleton instance data: %d\n", instance->data);
    } else {
        printf("Failed to create Singleton instance\n");
    }

    freeInstances();
    return 0;
}