#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton instance
static struct Singleton* instance = NULL;

// Singleton struct
struct Singleton {
    int data;
};

// Function to get the Singleton instance
struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Function to free the Singleton instance
void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));

    // Get the Singleton instance
    struct Singleton* s1 = getInstance();
    printf("Data in Singleton instance: %d\n", s1->data);

    // Get the same Singleton instance
    struct Singleton* s2 = getInstance();
    printf("Data in Singleton instance: %d\n", s2->data);

    // Free the Singleton instance
    freeInstance();

    return 0;
}