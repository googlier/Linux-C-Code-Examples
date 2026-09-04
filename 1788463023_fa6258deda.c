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
    void (*create)();
} Creator;

typedef struct {
    int id;
} Product;

Product* createProduct(int id) {
    Product* p = (Product*)malloc(sizeof(Product));
    p->id = id;
    return p;
}

Creator creators[2] = {
    {.create = createProduct},
    {.create = createProduct}
};

// Bridge Design Pattern
typedef struct {
    void (*draw)(int);
} Shape;

void drawCircle(int size) {
    printf("Drawing circle of size %d\n", size);
}

void drawSquare(int size) {
    printf("Drawing square of size %d\n", size);
}

Shape shapes[2] = {
    {.draw = drawCircle},
    {.draw = drawSquare}
};

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Creator* creator = &creators[rand() % 2];
    Product* product = creator->create(rand() % 10);
    printf("Product ID: %d\n", product->id);

    Shape* shape = &shapes[rand() % 2];
    shape->draw(rand() % 10);

    free(product);

    return 0;
}