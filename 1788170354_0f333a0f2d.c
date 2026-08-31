#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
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
    printf("Singleton data: %d\n", s1->data);

    struct Singleton* s2 = getInstance();
    printf("Singleton data: %d\n", s2->data);

    if (s1 == s2) {
        printf("Both variables point to the same instance\n");
    } else {
        printf("Different instances\n");
    }

    freeInstance();

    return 0;
}