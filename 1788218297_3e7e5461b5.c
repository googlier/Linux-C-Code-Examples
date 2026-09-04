#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Logger {
    static struct Logger* instance;
    void log(const char* message);
};

struct Logger* Logger::instance = NULL;

void Logger::log(const char* message) {
    printf("Log: %s\n", message);
}

struct Logger* Logger::getInstance() {
    if (instance == NULL) {
        instance = new Logger();
    }
    return instance;
}

// Problem: Implement a function to generate random numbers within a given range
// Solution: Using Singleton Design Pattern to ensure only one logger instance

void generateRandomNumbers(int start, int end, int count) {
    Logger* logger = Logger::getInstance();
    srand(time(0));
    for (int i = 0; i < count; i++) {
        int randomNumber = start + rand() % (end - start + 1);
        logger->log(randomNumber);
    }
}

int main() {
    generateRandomNumbers(1, 100, 10);
    return 0;
}