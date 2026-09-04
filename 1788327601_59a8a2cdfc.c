#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static struct Singleton *instance = NULL;
struct Singleton {
    int data;
    struct Singleton *clone(void);
};

struct Singleton* getInstance(int data) {
    if (instance == NULL) {
        instance = malloc(sizeof(struct Singleton));
        instance->data = data;
    }
    return instance;
}

struct Singleton* clone(void) {
    struct Singleton *newInstance = malloc(sizeof(struct Singleton));
    newInstance->data = instance->data;
    return newInstance;
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;

    struct Singleton *singleton1 = getInstance(data);
    struct Singleton *singleton2 = clone();

    printf("Singleton 1 data: %d\n", singleton1->data);
    printf("Singleton 2 data: %d\n", singleton2->data);

    if (singleton1 == singleton2) {
        printf("Singletons are the same instance\n");
    } else {
        printf("Singletons are different instances\n");
    }

    return 0;
}