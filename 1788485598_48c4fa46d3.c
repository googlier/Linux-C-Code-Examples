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
            return NULL;
        }
        instance->data = rand();
    }
    return instance;
}

void releaseInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    struct Singleton* singleton = getInstance();
    if (singleton != NULL) {
        printf("Singleton data: %d\n", singleton->data);
    } else {
        printf("Failed to create singleton instance\n");
    }
    releaseInstance();
    return 0;
}