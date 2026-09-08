#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
static int* instance = NULL;
static int value = 0;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = value;
    }
    return instance;
}

void setValue(int val) {
    value = val;
}

// Factory Method Design Pattern
typedef void (*Method)();

typedef struct {
    char* name;
    Method method;
} Operation;

void add() {
    *getInstance() += 1;
}

void subtract() {
    *getInstance() -= 1;
}

Operation operations[2] = {
    {"Add", add},
    {"Subtract", subtract}
};

Method getMethod(char* name) {
    for (int i = 0; i < 2; i++) {
        if (strcmp(operations[i].name, name) == 0) {
            return operations[i].method;
        }
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    int* instance = getInstance();
    setValue(5);

    int choice = rand() % 2;
    Method method = getMethod(choice ? "Add" : "Subtract");
    if (method != NULL) {
        method();
    }

    printf("Instance value: %d\n", *instance);

    free(instance);
    return 0;
}