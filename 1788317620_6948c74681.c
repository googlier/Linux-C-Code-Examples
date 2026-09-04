#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance(int value) {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
    }
    return instance;
}

// Factory Pattern
typedef enum { INTEGER, FLOAT } DataType;

typedef struct {
    DataType type;
    union {
        int intValue;
        float floatValue;
    } data;
} FactoryProduct;

FactoryProduct* createProduct(DataType type, void* value) {
    FactoryProduct* product = (FactoryProduct*)malloc(sizeof(FactoryProduct));
    product->type = type;
    if (type == INTEGER) {
        product->data.intValue = *(int*)value;
    } else if (type == FLOAT) {
        product->data.floatValue = *(float*)value;
    }
    return product;
}

void printProduct(FactoryProduct* product) {
    if (product->type == INTEGER) {
        printf("Integer: %d\n", product->data.intValue);
    } else if (product->type == FLOAT) {
        printf("Float: %.2f\n", product->data.floatValue);
    }
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance(42);
    printf("Singleton Value: %d\n", singletonInstance->value);

    // Factory Pattern Usage
    int intValue = rand() % 100;
    float floatValue = (float)rand() / RAND_MAX * 100.0;
    FactoryProduct* intProduct = createProduct(INTEGER, &intValue);
    FactoryProduct* floatProduct = createProduct(FLOAT, &floatValue);

    printf("Factory Created Products:\n");
    printProduct(intProduct);
    printProduct(floatProduct);

    free(intProduct);
    free(floatProduct);

    return 0;
}