```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Product {
    void (*use)(struct Product*);
} Product;

typedef struct ConcreteProduct {
    int value;
    void (*use)(struct Product*);
} ConcreteProduct;

void useProduct(Product *p) {
    ConcreteProduct *cp = (ConcreteProduct *)p;
    printf("Using product with value: %d\n", cp->value);
}

Product* createProduct(int value) {
    ConcreteProduct *p = (ConcreteProduct *)malloc(sizeof(ConcreteProduct));
    p->value = value;
    p->use = useProduct;
    return (Product *)p;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Example
    Singleton *s = getInstance();
    s->data = rand() % 100;
    printf("Singleton data: %d\n", s->data);

    // Factory Pattern Example
    Product *p = createProduct(rand() % 100);
    p->use(p);

    return 0;
}
```