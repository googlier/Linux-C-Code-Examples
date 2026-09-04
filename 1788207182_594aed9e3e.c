#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.data = rand() % 100;
    }
    return instance.instance;
}

// Factory Method Pattern
typedef struct Product {
    void (*use)(void);
} Product;

typedef struct Creator {
    Product* (*factoryMethod)(void);
} Creator;

Product* createProductA() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = ^{
        printf("Using Product A\n");
    };
    return product;
}

Product* createProductB() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->use = ^{
        printf("Using Product B\n");
    };
    return product;
}

Creator* getCreator(char* type) {
    if (strcmp(type, "A") == 0) {
        Creator* creator = (Creator*)malloc(sizeof(Creator));
        creator->factoryMethod = createProductA;
        return creator;
    } else if (strcmp(type, "B") == 0) {
        Creator* creator = (Creator*)malloc(sizeof(Creator));
        creator->factoryMethod = createProductB;
        return creator;
    }
    return NULL;
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    char type;
    printf("Enter type (A or B): ");
    scanf("%c", &type);

    Creator* creator = getCreator(&type);
    if (creator != NULL) {
        Product* product = creator->factoryMethod();
        product->use();
    } else {
        printf("Invalid type\n");
    }

    return 0;
}