#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

void setData(int data) {
    getInstance()->data = data;
}

int getData() {
    return getInstance()->data;
}

// Strategy Pattern
typedef void (*Operation)(int);

void operationA(int data) {
    printf("Operation A: %d\n", data * 2);
}

void operationB(int data) {
    printf("Operation B: %d\n", data + 10);
}

// Context Class
struct Context {
    Operation operation;
};

void executeOperation(struct Context* context, int data) {
    context->operation(data);
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getInstance();
    setData(rand() % 100);
    printf("Singleton Data: %d\n", getData());

    struct Context context;
    context.operation = operationA;
    executeOperation(&context, getData());

    context.operation = operationB;
    executeOperation(&context, getData());

    return 0;
}