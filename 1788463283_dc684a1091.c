#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
static struct Singleton {
    int data;
    struct Singleton *instance;
} *instance = NULL;

struct Singleton* getInstance(int data) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct {
    int (*createInstance)(int);
} Factory;

int createSingletonInstance(int data) {
    return getInstance(data)->data;
}

Factory factory = {
    .createInstance = createSingletonInstance
};

int main() {
    srand(time(NULL));

    int randomData = rand() % 100;
    struct Singleton* singleton = getInstance(randomData);
    printf("Singleton Data: %d\n", singleton->data);

    int factoryData = factory.createInstance(randomData);
    printf("Factory Method Data: %d\n", factoryData);

    return 0;
}