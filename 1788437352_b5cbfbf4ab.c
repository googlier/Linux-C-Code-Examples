#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            return NULL; // Handle memory allocation failure
        }
        instance->data = rand();
    }
    return instance;
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton1 = getInstance();
    struct Singleton* singleton2 = getInstance();

    if (singleton1 == singleton2) {
        printf("Singleton pattern is working correctly.\n");
    } else {
        printf("Singleton pattern is not working correctly.\n");
    }

    printf("Data in singleton instance: %d\n", singleton1->data);

    free(singleton1); // Free memory allocated by getInstance
    return 0;
}