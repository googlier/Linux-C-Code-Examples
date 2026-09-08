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
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    struct Singleton* singleton1 = getInstance();
    struct Singleton* singleton2 = getInstance();
    printf("Singleton Data: %d\n", singleton1->data);
    printf("Singleton Data: %d\n", singleton2->data);
    return 0;
}