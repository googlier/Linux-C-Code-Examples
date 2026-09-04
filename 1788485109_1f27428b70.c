#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)(int);
} Factory;

void createProductA(int data) {
    Singleton* instance = getInstance();
    instance->data = data;
}

void createProductB(int data) {
    Singleton* instance = getInstance();
    instance->data += data;
}

Factory* getFactory(char* type) {
    if (strcmp(type, "A") == 0) {
        Factory* factory = malloc(sizeof(Factory));
        factory->create = createProductA;
        return factory;
    } else if (strcmp(type, "B") == 0) {
        Factory* factory = malloc(sizeof(Factory));
        factory->create = createProductB;
        return factory;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char type;
    int data;

    printf("Enter type (A or B): ");
    scanf("%c", &type);
    printf("Enter data: ");
    scanf("%d", &data);

    Factory* factory = getFactory(&type);
    if (factory != NULL) {
        factory->create(data);
        Singleton* instance = getInstance();
        printf("Data in Singleton instance: %d\n", instance->data);
    } else {
        printf("Invalid type\n");
    }

    return 0;
}