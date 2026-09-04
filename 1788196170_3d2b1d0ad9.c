#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getSingletonInstance(int value) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = value;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    struct Singleton* singleton = getSingletonInstance(randomValue);
    printf("Singleton Data: %d\n", singleton->data);

    // Ensure the same value is always returned
    struct Singleton* singletonAgain = getSingletonInstance(0);
    printf("Singleton Data Again: %d\n", singletonAgain->data);

    if (singleton == singletonAgain) {
        printf("Singleton instance is correct.\n");
    } else {
        printf("Singleton instance is incorrect.\n");
    }

    return 0;
}