#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton pattern
typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = { {0}, 0 };
    return &instance;
}

void addToSingleton(int value) {
    Singleton* instance = getInstance();
    if (instance->count < ARRAY_SIZE) {
        instance->data[instance->count++] = value;
    }
}

// Factory pattern
typedef struct {
    int (*create)();
} Creator;

typedef struct {
    int value;
} Product;

Product* createProduct() {
    Product* product = (Product*)malloc(sizeof(Product));
    product->value = rand() % 100;
    return product;
}

Creator* getCreator() {
    static Creator creator = { .create = createProduct };
    return &creator;
}

int main() {
    srand(time(NULL));

    addToSingleton(42);
    addToSingleton(13);

    Creator* creator = getCreator();
    Product* product = creator->create();

    printf("Singleton values: ");
    for (int i = 0; i < getInstance()->count; i++) {
        printf("%d ", getInstance()->data[i]);
    }
    printf("\nProduct value: %d\n", product->value);

    free(product);
    return 0;
}