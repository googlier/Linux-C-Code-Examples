#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

// Singleton Design Pattern
typedef struct {
    int data[MAX];
    int count;
} DataContainer;

DataContainer* getInstance() {
    static DataContainer instance;
    if (instance.count == 0) {
        srand(time(NULL));
        for (int i = 0; i < MAX; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.count++;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int value;
} Product;

Product* createProduct(int type) {
    Product* product;
    switch (type) {
        case 1:
            product = (Product*)malloc(sizeof(Product));
            product->value = rand() % 50;
            break;
        case 2:
            product = (Product*)malloc(sizeof(Product));
            product->value = rand() % 100;
            break;
        default:
            product = NULL;
    }
    return product;
}

// Strategy Design Pattern
typedef void (*Operation)(int, int);

void add(int a, int b) {
    printf("Result: %d\n", a + b);
}

void subtract(int a, int b) {
    printf("Result: %d\n", a - b);
}

Operation getOperation(char op) {
    switch (op) {
        case '+':
            return add;
        case '-':
            return subtract;
        default:
            return NULL;
    }
}

int main() {
    DataContainer* container = getInstance();
    printf("Data: ");
    for (int i = 0; i < MAX; i++) {
        printf("%d ", container->data[i]);
    }
    printf("\n");

    Product* product = createProduct(1);
    printf("Product Value: %d\n", product->value);

    char op;
    int a, b;
    printf("Enter operation (+/-): ");
    scanf(" %c", &op);
    printf("Enter numbers: ");
    scanf("%d %d", &a, &b);
    Operation operation = getOperation(op);
    if (operation) {
        operation(a, b);
    } else {
        printf("Invalid operation\n");
    }

    free(product);
    return 0;
}