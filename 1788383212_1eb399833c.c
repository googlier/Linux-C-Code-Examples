#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Pattern
#define MAX_LOG_SIZE 1024

typedef struct {
    char log[MAX_LOG_SIZE];
} Logger;

Logger* logger_instance = NULL;

Logger* get_logger() {
    if (logger_instance == NULL) {
        logger_instance = (Logger*)malloc(sizeof(Logger));
        logger_instance->log[0] = '\0';
    }
    return logger_instance;
}

void log_message(const char* message) {
    Logger* logger = get_logger();
    int len = strlen(message);
    if (strlen(logger->log) + len + 1 > MAX_LOG_SIZE) {
        printf("Log buffer overflow\n");
        return;
    }
    strcat(logger->log, message);
    strcat(logger->log, "\n");
}

void print_log() {
    Logger* logger = get_logger();
    printf("Log:\n%s", logger->log);
}

int main() {
    log_message("Application started");
    log_message("Performing operation A");
    log_message("Performing operation B");
    print_log();
    return 0;
}