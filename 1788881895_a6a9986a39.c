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
        instance->data = 42;
    }
    return instance;
}

void freeInstance() {
    free(instance);
    instance = NULL;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        struct Singleton* singleton = getInstance();
        printf("Data from Singleton: %d\n", singleton->data);
        freeInstance();
    } else {
        printf("Singleton instance not accessed\n");
    }

    return 0;
}