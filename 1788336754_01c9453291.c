#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int instance = 0;
int* getInstance() {
    if (instance == 0) {
        instance = 1;
        return &instance;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(0));

    int* singletonInstance = getInstance();
    if (singletonInstance != NULL) {
        printf("Singleton instance created at address %p\n", (void*)singletonInstance);
    } else {
        printf("Singleton instance already exists\n");
    }

    int random_number = rand() % 100;
    printf("Random number: %d\n", random_number);

    return 0;
}