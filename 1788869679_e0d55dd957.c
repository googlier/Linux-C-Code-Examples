#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Design Pattern: Singleton
// Problem: Create a program that uses the Singleton pattern to ensure only one instance of a logger is created.

typedef struct Logger {
    FILE* file;
    int initialized;
} Logger;

Logger* get_logger() {
    static Logger instance;
    if (!instance.initialized) {
        instance.file = fopen("log.txt", "w");
        instance.initialized = 1;
    }
    return &instance;
}

void log_message(const char* message) {
    Logger* logger = get_logger();
    fprintf(logger->file, "%s\n", message);
}

int main() {
    srand(time(NULL));
    int log_count = rand() % 10 + 1;
    for (int i = 0; i < log_count; i++) {
        char message[100];
        snprintf(message, 100, "Log entry %d", i + 1);
        log_message(message);
    }
    return 0;
}