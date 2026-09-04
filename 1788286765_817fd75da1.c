#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getSingletonInstance(int newData) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance != NULL) {
            instance->data = newData;
        }
    }
    return instance;
}

void freeSingletonInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;

    struct Singleton* singleton = getSingletonInstance(randomData);
    printf("Singleton Data: %d\n", singleton->data);

    freeSingletonInstance();
    return 0;
}