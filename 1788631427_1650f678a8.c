#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Design Pattern: Singleton

struct Logger {
    FILE *file;
    struct Logger *instance;
};

struct Logger* get_logger() {
    static struct Logger instance;
    if (instance.instance == NULL) {
        instance.file = fopen("log.txt", "w");
        instance.instance = &instance;
    }
    return instance.instance;
}

void log_message(const char *message) {
    struct Logger *logger = get_logger();
    fprintf(logger->file, "%s\n", message);
    fflush(logger->file);
}

int main() {
    log_message("Program started");
    // Simulate some operations
    log_message("Operation 1 completed");
    log_message("Operation 2 completed");
    log_message("Program ended");
    return 0;
}