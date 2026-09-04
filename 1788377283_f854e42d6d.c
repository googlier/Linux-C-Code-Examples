#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Factory Design Pattern
typedef struct {
    int (*create)(int);
} Factory;

typedef struct {
    int value;
} Product;

int createProduct(int value) {
    Product *p = (Product *)malloc(sizeof(Product));
    if (p == NULL) return -1;
    p->value = value;
    return 0;
}

int main() {
    srand(time(0));
    int randomValue = rand() % MAX;

    Factory factory = {createProduct};
    int result = factory.create(randomValue);

    if (result == 0) {
        printf("Product created with value: %d\n", randomValue);
    } else {
        printf("Failed to create product\n");
    }

    return 0;
}