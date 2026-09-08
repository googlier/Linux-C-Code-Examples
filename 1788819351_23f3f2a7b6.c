#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % ARRAY_SIZE;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)(void);
} Creator;

void createProductA() {
    printf("Product A created\n");
}

void createProductB() {
    printf("Product B created\n");
}

Creator* getCreator(char type) {
    if (type == 'A') {
        return (Creator*)malloc(sizeof(Creator));
        ((Creator*)res)->create = createProductA;
    } else if (type == 'B') {
        return (Creator*)malloc(sizeof(Creator));
        ((Creator*)res)->create = createProductB;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    struct Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Factory Method Pattern Usage
    char type = rand() % 2 + 'A';
    Creator* creator = getCreator(type);
    creator->create();

    return 0;
}