#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

static int instance_count = 0;
static FILE* instance = NULL;

FILE* getInstance() {
    if (instance_count < MAX_INSTANCE) {
        instance = fopen("temp.txt", "w+");
        instance_count++;
    }
    return instance;
}

void releaseInstance() {
    if (instance) {
        fclose(instance);
        instance = NULL;
        instance_count--;
    }
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int, int);
} Strategy;

void add(int a, int b) {
    printf("Result: %d\n", a + b);
}

void subtract(int a, int b) {
    printf("Result: %d\n", a - b);
}

void multiply(int a, int b) {
    printf("Result: %d\n", a * b);
}

void divide(int a, int b) {
    if (b != 0) {
        printf("Result: %d\n", a / b);
    } else {
        printf("Error: Division by zero\n");
    }
}

Strategy strategies[4] = {add, subtract, multiply, divide};

// Main Program
int main() {
    srand(time(0));
    int num1 = rand() % 100;
    int num2 = rand() % 100;
    int operation = rand() % 4;

    FILE* file = getInstance();
    fprintf(file, "Random numbers: %d %d\n", num1, num2);
    releaseInstance();

    strategies[operation](num1, num2);

    return 0;
}