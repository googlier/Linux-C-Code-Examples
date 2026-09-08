#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getSingletonInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance != NULL) {
            instance->data = rand() % 100;
        }
    }
    return instance;
}

void setSingletonData(int value) {
    if (instance != NULL) {
        instance->data = value;
    }
}

int getSingletonData() {
    if (instance != NULL) {
        return instance->data;
    }
    return -1;
}

void destroySingletonInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getSingletonInstance();
    printf("Initial Data: %d\n", getSingletonData());

    setSingletonData(42);
    printf("Updated Data: %d\n", getSingletonData());

    destroySingletonInstance();
    printf("Destroyed Instance\n");

    return 0;
}