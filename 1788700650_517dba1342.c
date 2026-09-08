#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10
static int object_count = 0;
static void* objects[MAX_OBJECTS];

void* SingletonCreate(void* (*create_func)()) {
    if (object_count < MAX_OBJECTS) {
        void* object = create_func();
        objects[object_count++] = object;
        return object;
    } else {
        printf("Cannot create more objects. Maximum limit reached.\n");
        return NULL;
    }
}

void SingletonDestroy(void* object) {
    for (int i = 0; i < object_count; i++) {
        if (objects[i] == object) {
            free(objects[i]);
            for (int j = i; j < object_count - 1; j++) {
                objects[j] = objects[j + 1];
            }
            object_count--;
            return;
        }
    }
    printf("Object not found.\n");
}

// Factory Method Design Pattern
typedef void (*ObjectFactory)();

void* FactoryCreate(ObjectFactory create_func) {
    return create_func();
}

// Product Interface
typedef struct {
    void (*print)();
} Product;

// Concrete Product A
typedef struct {
    Product base;
} ProductA;

void ProductA_Print(Product* product) {
    printf("Product A\n");
}

Product* ProductA_Create() {
    ProductA* product = (ProductA*)malloc(sizeof(ProductA));
    product->base.print = ProductA_Print;
    return (Product*)product;
}

// Concrete Product B
typedef struct {
    Product base;
} ProductB;

void ProductB_Print(Product* product) {
    printf("Product B\n");
}

Product* ProductB_Create() {
    ProductB* product = (ProductB*)malloc(sizeof(ProductB));
    product->base.print = ProductB_Print;
    return (Product*)product;
}

int main() {
    srand(time(NULL));

    ObjectFactory product_factories[2];
    product_factories[0] = ProductA_Create;
    product_factories[1] = ProductB_Create;

    Product* product = FactoryCreate(product_factories[rand() % 2]);
    product->print();

    SingletonDestroy(product);

    return 0;
}