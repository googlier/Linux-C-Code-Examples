#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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

void useSingleton() {
    struct Singleton* singleton = getSingletonInstance();
    printf("Singleton data: %d\n", singleton->data);
}

int main() {
    srand(time(NULL));
    useSingleton();
    useSingleton(); // This should print the same data as above
    return 0;
}