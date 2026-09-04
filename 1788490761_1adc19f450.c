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

typedef struct {
    void (*operation)();
} Product;

void createProductA() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->operation = []() {
        printf("Product A operation\n");
    };
    product->operation();
}

void createProductB() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->operation = []() {
        printf("Product B operation\n");
    };
    product->operation();
}

Creator* getCreator(char* type) {
    if (strcmp(type, "A") == 0) {
        Creator* creator = (Creator*)malloc(sizeof(Creator));
        creator->create = createProductA;
        return creator;
    } else if (strcmp(type, "B") == 0) {
        Creator* creator = (Creator*)malloc(sizeof(Creator));
        creator->create = createProductB;
        return creator;
    }
    return NULL;
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Creator* creator = getCreator("A");
    if (creator != NULL) {
        creator->create();
        free(creator);
    }

    creator = getCreator("B");
    if (creator != NULL) {
        creator->create();
        free(creator);
    }

    return 0;
}