#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Design Pattern: Singleton
// Singleton instance
static FILE* file_instance = NULL;

// Function to get the Singleton instance
FILE* get_file_instance() {
    if (file_instance == NULL) {
        file_instance = fopen("log.txt", "w");
        if (file_instance == NULL) {
            perror("Failed to open file");
            exit(EXIT_FAILURE);
        }
    }
    return file_instance;
}

// Function to log data
void log_data(const char* data) {
    FILE* file = get_file_instance();
    fprintf(file, "%s\n", data);
    fclose(file);
}

int main() {
    srand(time(NULL));
    int numbers[SIZE];

    // Generate random numbers and log them
    for (int i = 0; i < SIZE; i++) {
        numbers[i] = rand() % 100;
        log_data(numbers[i]);
    }

    return 0;
}