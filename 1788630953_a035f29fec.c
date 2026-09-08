#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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

// Factory Design Pattern
typedef struct {
    void (*create)(void*);
} Factory;

void createSingleton(void* obj) {
    struct Singleton* singleton = (struct Singleton*)obj;
    singleton->data = rand() % 100;
}

Factory factory = {createSingleton};

int main() {
    srand(time(NULL));
    
    struct Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);
    
    factory.create(singleton);
    printf("Factory updated data: %d\n", singleton->data);
    
    free(singleton);
    return 0;
}