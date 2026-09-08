#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Design Pattern: Singleton
// Problem: Implement a thread-safe Singleton pattern to manage a log file

#define LOG_FILE "app.log"

typedef struct {
    FILE *file;
    int open;
} Logger;

Logger* logger_instance = NULL;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

Logger* get_logger() {
    if (logger_instance == NULL) {
        pthread_mutex_lock(&mutex);
        if (logger_instance == NULL) {
            logger_instance = (Logger*)malloc(sizeof(Logger));
            logger_instance->file = fopen(LOG_FILE, "a");
            logger_instance->open = 1;
        }
        pthread_mutex_unlock(&mutex);
    }
    return logger_instance;
}

void log_message(const char* message) {
    Logger* logger = get_logger();
    if (logger->open) {
        fprintf(logger->file, "%s\n", message);
        fflush(logger->file);
    }
}

void close_logger() {
    Logger* logger = get_logger();
    if (logger->open) {
        logger->open = 0;
        fclose(logger->file);
        free(logger);
        logger_instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    int num_logs = rand() % 10 + 1;

    for (int i = 0; i < num_logs; i++) {
        char message[256];
        snprintf(message, sizeof(message), "Log entry %d", i + 1);
        log_message(message);
        usleep(rand() % 1000000);
    }

    close_logger();

    return 0;
}