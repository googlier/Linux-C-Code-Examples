#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getSingletonInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0));
    struct Singleton* s1 = getSingletonInstance();
    struct Singleton* s2 = getSingletonInstance();
    printf("Singleton Data: %d\n", s1->data);
    printf("Singleton Data: %d\n", s2->data);
    return 0;
}