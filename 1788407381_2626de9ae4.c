#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton instance pointer
static struct Singleton* instance = NULL;

// Singleton structure
struct Singleton {
    int data;
};

// Create a new Singleton instance
struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Free the Singleton instance
void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    struct Singleton* singleton1 = getInstance();
    printf("Singleton data: %d\n", singleton1->data);

    struct Singleton* singleton2 = getInstance();
    printf("Singleton data: %d\n", singleton2->data);

    if (singleton1 == singleton2) {
        printf("Both variables point to the same instance\n");
    } else {
        printf("Both variables point to different instances\n");
    }

    freeInstance();

    return 0;
}