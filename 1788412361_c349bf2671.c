#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0));
    struct Singleton* singleton1 = getInstance();
    struct Singleton* singleton2 = getInstance();
    printf("Data in Singleton 1: %d\n", singleton1->data);
    printf("Data in Singleton 2: %d\n", singleton2->data);
    if (singleton1 == singleton2) {
        printf("Both singletons point to the same instance.\n");
    }
    return 0;
}