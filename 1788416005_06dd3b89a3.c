#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void destroyInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(0));
    
    struct Singleton *singleton1 = getInstance();
    struct Singleton *singleton2 = getInstance();
    
    printf("Data in singleton1: %d\n", singleton1->data);
    printf("Data in singleton2: %d\n", singleton2->data);
    
    if (singleton1 == singleton2) {
        printf("singleton1 and singleton2 are the same instance\n");
    } else {
        printf("singleton1 and singleton2 are different instances\n");
    }
    
    destroyInstance();
    
    return 0;
}