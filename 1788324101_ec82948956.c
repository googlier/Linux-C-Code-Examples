#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int instanceCount;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.instanceCount++;
    if (instance.instanceCount > MAX_INSTANCES) {
        printf("Error: Exceeded maximum number of instances\n");
        exit(1);
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*operation)(int);
} Operation;

void operationA(int value) {
    printf("Operation A: %d\n", value);
}

void operationB(int value) {
    printf("Operation B: %d\n", value);
}

Operation* createOperation(int type) {
    Operation* op = (Operation*)malloc(sizeof(Operation));
    if (type == 1) {
        op->operation = operationA;
    } else if (type == 2) {
        op->operation = operationB;
    } else {
        printf("Error: Invalid operation type\n");
        free(op);
        exit(1);
    }
    return op;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    singleton->data = rand() % 100;
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Pattern Usage
    int operationType = rand() % 2 + 1;
    Operation* op = createOperation(operationType);
    op->operation(singleton->data);

    free(op);
    return 0;
}