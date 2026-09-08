#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
#define MAX_OBJECTS 5

typedef struct {
    int data;
} Singleton;

typedef struct {
    Singleton* (*createInstance)();
} SingletonFactory;

Singleton* instance[MAX_OBJECTS] = {NULL};

Singleton* getInstance() {
    static int count = 0;
    if (count < MAX_OBJECTS) {
        if (instance[count] == NULL) {
            instance[count] = (Singleton*)malloc(sizeof(Singleton));
            instance[count]->data = rand();
        }
        count++;
        return instance[count - 1];
    }
    return NULL;
}

SingletonFactory* singletonFactory = (SingletonFactory*)malloc(sizeof(SingletonFactory));
singletonFactory->createInstance = getInstance;

int main() {
    srand(time(NULL));

    Singleton* obj1 = singletonFactory->createInstance();
    Singleton* obj2 = singletonFactory->createInstance();

    if (obj1 != NULL && obj2 != NULL) {
        printf("Object 1 data: %d\n", obj1->data);
        printf("Object 2 data: %d\n", obj2->data);
        printf("Data comparison: %s\n", (obj1->data == obj2->data) ? "Equal" : "Not Equal");
    } else {
        printf("Failed to create instance\n");
    }

    for (int i = 0; i < MAX_OBJECTS; i++) {
        if (instance[i] != NULL) {
            free(instance[i]);
        }
    }

    free(singletonFactory);

    return 0;
}