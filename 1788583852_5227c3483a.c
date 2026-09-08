#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Problem: Implement a Singleton pattern to create a single instance of a logger that writes to a file

#define LOG_FILE "app.log"

typedef struct Logger {
    FILE* file;
    struct Logger* instance;
} Logger;

Logger* Logger_getInstance() {
    static Logger instance;
    if (!instance.instance) {
        instance.file = fopen(LOG_FILE, "a");
        instance.instance = &instance;
    }
    return instance.instance;
}

void Logger_log(const char* message) {
    Logger* logger = Logger_getInstance();
    fprintf(logger->file, "%s\n", message);
}

int main() {
    srand(time(NULL));

    Logger_log("Application started");
    Logger_log("Random number: %d", rand() % 100);

    fclose(Logger_getInstance()->file);

    return 0;
}