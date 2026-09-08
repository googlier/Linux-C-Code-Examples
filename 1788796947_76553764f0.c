#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
struct Singleton {
    static struct Singleton* instance;
    int value;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getSingletonInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % MAX_NUM;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    struct Singleton* singleton = getSingletonInstance();
    printf("Singleton value: %d\n", singleton->value);
    return 0;
}