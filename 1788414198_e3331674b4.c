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
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    struct Singleton* singleton = getInstance();
    singleton->data = rand() % 100;
    printf("Singleton Data: %d\n", singleton->data);
    return 0;
}