#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

static int instance_count = 0;
static void* instances[MAX_INSTANCES] = {NULL};

void* SingletonGetInstance() {
    if (instance_count < MAX_INSTANCES) {
        instances[instance_count++] = malloc(sizeof(int));
        *(int*)instances[instance_count-1] = rand();
    }
    return instances[0];
}

void SingletonFreeInstance() {
    if (instance_count > 0) {
        free(instances[instance_count-1]);
        instance_count--;
    }
}

// Factory Pattern
typedef void (*Operation)(int, int);

void Add(int a, int b) {
    printf("Addition: %d + %d = %d\n", a, b, a + b);
}

void Subtract(int a, int b) {
    printf("Subtraction: %d - %d = %d\n", a, b, a - b);
}

Operation GetOperation(char op) {
    switch (op) {
        case '+':
            return Add;
        case '-':
            return Subtract;
        default:
            return NULL;
    }
}

int main() {
    srand(time(NULL));

    void* instance = SingletonGetInstance();
    printf("Random Number: %d\n", *(int*)instance);

    char op = rand() % 2 == 0 ? '+' : '-';
    Operation operation = GetOperation(op);
    if (operation != NULL) {
        int a = rand() % 100;
        int b = rand() % 100;
        operation(a, b);
    }

    SingletonFreeInstance();
    return 0;
}