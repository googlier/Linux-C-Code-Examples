#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Pattern
typedef struct {
    int *data;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {NULL, 0};
    if (instance.data == NULL) {
        instance.data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        instance.size = ARRAY_SIZE;
        srand(time(0));
        for (int i = 0; i < instance.size; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

// Factory Pattern
typedef struct {
    int value;
} Product;

Product* createProduct(int type) {
    switch (type) {
        case 0: return (Product*)malloc(sizeof(Product));
        case 1: return (Product*)malloc(2 * sizeof(Product));
        default: return NULL;
    }
}

// Observer Pattern
typedef struct {
    int (*update)(int);
} Observer;

int notify(int value) {
    printf("Observer received: %d\n", value);
    return 0;
}

void addObserver(Observer *observer, int (*updateFunc)(int)) {
    observer->update = updateFunc;
}

int main() {
    Singleton *singleton = getInstance();
    printf("Singleton data: ");
    for (int i = 0; i < singleton->size; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");

    Product *product = createProduct(0);
    printf("Product created with type 0\n");

    Observer observer;
    addObserver(&observer, notify);
    observer.update(42);

    free(singleton->data);
    free(singleton);
    free(product);

    return 0;
}