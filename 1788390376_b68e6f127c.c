#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 100
typedef struct {
    int data;
} Singleton;

static Singleton* instance = NULL;
static int object_count = 0;

Singleton* getInstance(int data) {
    if (instance == NULL && object_count < MAX_OBJECTS) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        object_count++;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        object_count = 0;
    }
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 1000;

    Singleton* obj = getInstance(randomData);
    printf("Singleton Data: %d\n", obj->data);

    freeInstance();
    return 0;
}