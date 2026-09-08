#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE *logFile = NULL;

void initLog() {
    if (logFile == NULL) {
        logFile = fopen("app.log", "w");
        if (logFile == NULL) {
            printf("Failed to open log file\n");
            exit(1);
        }
    }
}

void logMessage(const char *message) {
    if (logFile != NULL) {
        fprintf(logFile, "%s\n", message);
    }
}

void closeLog() {
    if (logFile != NULL) {
        fclose(logFile);
        logFile = NULL;
    }
}

// Strategy Pattern
typedef void (*CalculationStrategy)(int, int);

void add(int a, int b) {
    logMessage("Adding: %d + %d = %d", a, b, a + b);
}

void subtract(int a, int b) {
    logMessage("Subtracting: %d - %d = %d", a, b, a - b);
}

void multiply(int a, int b) {
    logMessage("Multiplying: %d * %d = %d", a, b, a * b);
}

void divide(int a, int b) {
    if (b != 0) {
        logMessage("Dividing: %d / %d = %d", a, b, a / b);
    } else {
        logMessage("Cannot divide by zero");
    }
}

int main() {
    srand(time(0));

    CalculationStrategy strategies[] = {add, subtract, multiply, divide};
    int numStrategies = sizeof(strategies) / sizeof(strategies[0]);

    int num1 = rand() % 100;
    int num2 = rand() % 100;

    initLog();
    logMessage("Starting calculation with numbers %d and %d", num1, num2);

    int strategyIndex = rand() % numStrategies;
    CalculationStrategy selectedStrategy = strategies[strategyIndex];

    selectedStrategy(num1, num2);

    logMessage("Calculation completed");
    closeLog();

    return 0;
}