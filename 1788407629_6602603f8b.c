#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton pattern implementation
static struct Singleton *instance = NULL;
struct Singleton {
    int value;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0));
    struct Singleton *singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    return 0;
}