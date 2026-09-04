#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
static struct Singleton {
    int data;
    struct Singleton* instance;
} singleton;

struct Singleton* getInstance(int data) {
    if (singleton.instance == NULL) {
        singleton.data = data;
        singleton.instance = &singleton;
    }
    return singleton.instance;
}

void destroyInstance() {
    singleton.instance = NULL;
}

int main() {
    srand(time(NULL));

    // Create Singleton instance
    struct Singleton* instance = getInstance(rand() % 100);

    // Use Singleton instance
    printf("Singleton data: %d\n", instance->data);

    // Destroy Singleton instance
    destroyInstance();

    return 0;
}