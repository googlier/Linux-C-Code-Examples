#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        if (MAX_INSTANCES == 1) {
            instance = (struct Singleton*)malloc(sizeof(struct Singleton));
            if (instance != NULL) {
                instance->data = rand() % 100;
            }
        } else {
            fprintf(stderr, "Maximum number of instances reached\n");
            exit(EXIT_FAILURE);
        }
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
    printf("Singleton data: %d\n", singleton->data);

    freeInstance();

    return 0;
}