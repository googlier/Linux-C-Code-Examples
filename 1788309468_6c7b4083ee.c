#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance[MAX_INSTANCES] = {NULL};
    static int count = 0;

    if (count < MAX_INSTANCES && instance[count] == NULL) {
        instance[count] = (Singleton*)malloc(sizeof(Singleton));
        instance[count]->data = rand() % 100;
        count++;
    }

    return instance[0];
}

// Strategy Design Pattern
typedef void (*Operation)(int, int);
void add(int a, int b) { printf("%d + %d = %d\n", a, b, a + b); }
void subtract(int a, int b) { printf("%d - %d = %d\n", a, b, a - b); }

// Factory Design Pattern
typedef struct {
    Operation operation;
} OperationFactory;

OperationFactory* createFactory(int choice) {
    static OperationFactory* factory = NULL;

    if (factory == NULL) {
        factory = (OperationFactory*)malloc(sizeof(OperationFactory));
        if (choice == 1) {
            factory->operation = add;
        } else if (choice == 2) {
            factory->operation = subtract;
        }
    }

    return factory;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    int choice = rand() % 2 + 1;
    OperationFactory* factory = createFactory(choice);
    int a = rand() % 10;
    int b = rand() % 10;
    factory->operation(a, b);

    return 0;
}