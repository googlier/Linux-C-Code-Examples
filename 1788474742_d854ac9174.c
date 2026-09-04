#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int count = 0;

    if (count < MAX_INSTANCES) {
        instance[count].data = rand() % 100;
        count++;
        return &instance[0];
    } else {
        printf("Singleton instance limit reached\n");
        return NULL;
    }
}

// Strategy Design Pattern
typedef struct {
    int (*operation)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

void executeStrategy(Strategy* strategy, int a, int b) {
    int result = strategy->operation(a, b);
    printf("Result: %d\n", result);
}

int main() {
    srand(time(0));

    // Create Singleton instance
    Singleton* singleton = getInstance();
    if (singleton != NULL) {
        printf("Singleton Data: %d\n", singleton->data);
    }

    // Strategy Pattern
    Strategy strategy;
    int choice = rand() % 2;

    if (choice == 0) {
        strategy.operation = add;
    } else {
        strategy.operation = subtract;
    }

    int num1 = rand() % 50;
    int num2 = rand() % 50;

    printf("Numbers: %d, %d\n", num1, num2);
    executeStrategy(&strategy, num1, num2);

    return 0;
}