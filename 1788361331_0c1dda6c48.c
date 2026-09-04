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

int main() {
    srand(time(0));
    struct Singleton* singleton1 = getInstance();
    struct Singleton* singleton2 = getInstance();

    printf("Singleton Data 1: %d\n", singleton1->data);
    printf("Singleton Data 2: %d\n", singleton2->data);

    if (singleton1 == singleton2) {
        printf("Both instances are the same\n");
    } else {
        printf("Both instances are different\n");
    }

    return 0;
}