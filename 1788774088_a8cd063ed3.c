#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % MAX;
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
    printf("Singleton Data: %d\n", singleton->data);

    freeInstance();

    return 0;
}