#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;
struct Singleton {
    int value;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->value = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    struct Singleton *singleton = getInstance();
    if (singleton != NULL) {
        printf("Singleton Value: %d\n", singleton->value);
    } else {
        printf("Failed to create Singleton instance\n");
    }
    return 0;
}