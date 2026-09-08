#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            return NULL;
        }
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
    printf("Data from s1: %d\n", s1->data);

    struct Singleton* s2 = getInstance();
    printf("Data from s2: %d\n", s2->data);

    if (s1 == s2) {
        printf("Singleton pattern works\n");
    } else {
        printf("Singleton pattern failed\n");
    }

    freeInstance();

    return 0;
}