#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)();
} Creator;

void createProductA() {
    printf("Product A created\n");
}

void createProductB() {
    printf("Product B created\n");
}

Creator* getCreator(char* type) {
    if (strcmp(type, "A") == 0) {
        return (Creator*)createProductA;
    } else if (strcmp(type, "B") == 0) {
        return (Creator*)createProductB;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Using Singleton
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Using Factory Method
    char type = 'A' + rand() % 2;
    Creator* creator = getCreator(&type);
    if (creator != NULL) {
        creator->create();
    } else {
        printf("Invalid type\n");
    }

    return 0;
}