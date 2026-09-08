#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000

// Singleton Design Pattern
typedef struct {
    int data;
    int *array;
} Singleton;

Singleton *getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.array == NULL) {
        instance.array = (int *)malloc(ARRAY_SIZE * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.array[i] = rand();
        }
    }
    return &instance;
}

// Strategy Design Pattern
typedef void (*Operation)(int, int);

void add(int a, int b) {
    printf("Add: %d + %d = %d\n", a, b, a + b);
}

void subtract(int a, int b) {
    printf("Subtract: %d - %d = %d\n", a, b, a - b);
}

Operation chooseOperation(char op) {
    switch(op) {
        case '+':
            return add;
        case '-':
            return subtract;
        default:
            return NULL;
    }
}

int main() {
    Singleton *singleton = getInstance();
    printf("Random Number: %d\n", singleton->array[rand() % ARRAY_SIZE]);

    char op;
    printf("Enter operation (+ or -): ");
    scanf(" %c", &op);
    Operation operation = chooseOperation(op);
    if (operation != NULL) {
        int a, b;
        printf("Enter two numbers: ");
        scanf("%d %d", &a, &b);
        operation(a, b);
    } else {
        printf("Invalid operation\n");
    }

    return 0;
}