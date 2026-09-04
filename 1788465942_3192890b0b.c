#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton instance
static struct Singleton *instance = NULL;

// Singleton structure
struct Singleton {
    int data;
};

// Singleton constructor
struct Singleton* getSingleton() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        instance->data = rand() % 100;
    }
    return instance;
}

// Client code
int main() {
    srand(time(NULL));

    struct Singleton *singleton = getSingleton();
    printf("Singleton data: %d\n", singleton->data);

    struct Singleton *singleton2 = getSingleton();
    printf("Singleton data (should be the same): %d\n", singleton2->data);

    return 0;
}