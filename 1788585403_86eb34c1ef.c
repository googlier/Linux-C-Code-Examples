#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;
struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 42;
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
    struct Singleton* singleton = getInstance();
    printf("Data in Singleton: %d\n", singleton->data);

    // Modify data
    singleton->data = rand() % 100;
    printf("Modified Data: %d\n", singleton->data);

    // Free instance
    freeInstance();

    return 0;
}