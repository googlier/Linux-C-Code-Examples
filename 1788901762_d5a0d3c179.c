#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Problem: Implement a Singleton pattern to ensure only one instance of a logger is created

// Logger structure
typedef struct Logger {
    FILE *file;
} Logger;

// Singleton instance
Logger *logger_instance = NULL;

// Function to get the singleton instance of Logger
Logger* get_logger() {
    if (logger_instance == NULL) {
        logger_instance = (Logger*)malloc(sizeof(Logger));
        if (logger_instance != NULL) {
            logger_instance->file = fopen("log.txt", "w");
        }
    }
    return logger_instance;
}

// Function to log a message
void log_message(const char *message) {
    Logger *logger = get_logger();
    if (logger != NULL && logger->file != NULL) {
        fprintf(logger->file, "%s\n", message);
    }
}

int main() {
    srand(time(NULL));
    int random_number = rand() % 100;

    log_message("Random number generated: ");
    log_message((char*)malloc(sizeof(char) * 20)); // Free this after logging

    return 0;
}