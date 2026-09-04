#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static struct Singleton* instance = NULL;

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
    struct Singleton* s1 = getInstance();
    printf("Data in Singleton: %d\n", s1->data);

    struct Singleton* s2 = getInstance();
    printf("Data in Singleton: %d\n", s2->data);

    freeInstance();
    return 0;
}