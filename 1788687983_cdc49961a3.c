#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* singletonGetInstance() {
    static int instance = 0;
    if (instance == 0) {
        instance = 1;
        return (void*)1;
    }
    return (void*)0;
}

int main() {
    srand(time(0));
    int choice = rand() % 3;
    if (choice == 0) {
        printf("Singleton Pattern\n");
        if (singletonGetInstance() != 0) {
            printf("Instance already created\n");
        } else {
            printf("Instance created\n");
        }
    } else if (choice == 1) {
        printf("Decorator Pattern\n");
        int baseValue = rand() % 100;
        int additionalValue = rand() % 50;
        int result = baseValue + additionalValue;
        printf("Base Value: %d, Additional Value: %d, Result: %d\n", baseValue, additionalValue, result);
    } else {
        printf("Strategy Pattern\n");
        int num1 = rand() % 10;
        int num2 = rand() % 10;
        int (*operation)(int, int);
        operation = (num2 != 0) ? (int (*)(int, int))(&divide) : (int (*)(int, int))(&multiply);
        int result = operation(num1, num2);
        printf("Num1: %d, Num2: %d, Result: %d\n", num1, num2, result);
    }
    return 0;
}

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int multiply(int a, int b) {
    return a * b;
}

int divide(int a, int b) {
    return a / b;
}