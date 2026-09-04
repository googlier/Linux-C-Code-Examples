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

    struct Singleton* singleton1 = getInstance();
    printf("Singleton1 data: %d\n", singleton1->data);

    struct Singleton* singleton2 = getInstance();
    printf("Singleton2 data: %d\n", singleton2->data);

    if (singleton1 == singleton2) {
        printf("Singleton instance is shared\n");
    } else {
        printf("Singleton instance is not shared\n");
    }

    freeInstance();

    return 0;
}