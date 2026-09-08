#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int value;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % MAX;
    }
    return instance;
}

void displayValue() {
    struct Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);
}

int main() {
    srand(time(NULL));
    displayValue();
    return 0;
}