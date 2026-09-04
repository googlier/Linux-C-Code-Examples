#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    struct Singleton *singleton1 = getInstance();
    struct Singleton *singleton2 = getInstance();
    printf("Singleton 1 data: %d\n", singleton1->data);
    printf("Singleton 2 data: %d\n", singleton2->data);
    if (singleton1 == singleton2) {
        printf("Both instances point to the same memory location\n");
    } else {
        printf("Instances point to different memory locations\n");
    }
    freeInstance();
    return 0;
}