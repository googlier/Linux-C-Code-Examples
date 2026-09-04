#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE* logger = NULL;

FILE* get_logger() {
    if (logger == NULL) {
        logger = fopen("log.txt", "w");
        if (logger == NULL) {
            perror("Failed to open log file");
            exit(EXIT_FAILURE);
        }
    }
    return logger;
}

void log_message(const char* message) {
    FILE* log = get_logger();
    fprintf(log, "%s\n", message);
    fflush(log);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        int num = rand() % 100;
        log_message("Random number: ");
        fprintf(stdout, "%d\n", num);
    }

    if (logger != NULL) {
        fclose(logger);
    }

    return 0;
}