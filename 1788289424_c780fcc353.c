#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton design pattern implementation
#define MAX_LOG_ENTRIES 100

typedef struct {
    char entries[MAX_LOG_ENTRIES][256];
    int count;
} Logger;

Logger* logger = NULL;

Logger* get_logger() {
    if (logger == NULL) {
        logger = (Logger*)malloc(sizeof(Logger));
        logger->count = 0;
    }
    return logger;
}

void log_message(const char* message) {
    Logger* log = get_logger();
    if (log->count < MAX_LOG_ENTRIES) {
        strcpy(log->entries[log->count], message);
        log->count++;
    }
}

void print_logs() {
    Logger* log = get_logger();
    for (int i = 0; i < log->count; i++) {
        printf("%s\n", log->entries[i]);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        int length = rand() % 20 + 1;
        char* message = (char*)malloc(length + 1);
        for (int j = 0; j < length; j++) {
            message[j] = 'a' + rand() % 26;
        }
        message[length] = '\0';
        log_message(message);
        free(message);
    }

    print_logs();

    free(logger->entries);
    free(logger);

    return 0;
}