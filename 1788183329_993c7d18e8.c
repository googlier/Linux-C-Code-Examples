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

// Factory Design Pattern
typedef struct {
    struct Singleton* (*create)();
} Factory;

Factory factory = {getInstance};

int main() {
    srand(time(NULL));

    struct Singleton* singleton1 = factory.create();
    struct Singleton* singleton2 = factory.create();

    printf("Data of singleton1: %d\n", singleton1->data);
    printf("Data of singleton2: %d\n", singleton2->data);

    if (singleton1 == singleton2) {
        printf("Both singletons point to the same instance.\n");
    } else {
        printf("Singletons point to different instances.\n");
    }

    free(singleton1);
    free(singleton2);

    return 0;
}