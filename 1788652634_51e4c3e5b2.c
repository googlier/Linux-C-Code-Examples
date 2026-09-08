#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* get_instance(int data) {
    if (instance_count >= MAX_INSTANCES) {
        printf("Cannot create more than one instance\n");
        return NULL;
    }
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            return NULL;
        }
        instance->data = data;
        instance_count++;
    } else {
        instance->data = data;
    }
    return instance;
}

// Problem: Implement a function to calculate the factorial of a number using recursion and the Singleton design pattern to limit the number of instances

int factorial(int n) {
    if (n == 0) return 1;
    return n * factorial(n - 1);
}

int main() {
    srand(time(0));
    int data = rand() % 10;
    Singleton* singleton_instance = get_instance(data);
    if (singleton_instance != NULL) {
        printf("Factorial of %d is %d\n", data, factorial(data));
    }
    return 0;
}