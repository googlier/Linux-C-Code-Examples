#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static FILE* log_file = NULL;

// Singleton instance getter
FILE* get_log_file() {
    if (log_file == NULL) {
        log_file = fopen("log.txt", "w");
        if (log_file == NULL) {
            fprintf(stderr, "Failed to open log file\n");
            exit(1);
        }
    }
    return log_file;
}

// Function to log messages
void log_message(const char* message) {
    FILE* file = get_log_file();
    fprintf(file, "%s\n", message);
    fflush(file);
}

// Function to generate random numbers
int generate_random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int main() {
    srand(time(NULL));

    int random_number = generate_random_number(1, 100);
    log_message("Random Number Generated: ");
    log_message(int_to_string(random_number));

    return 0;
}