#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton instance
static FILE* file = NULL;

// Function to get the singleton instance
FILE* getInstance() {
    if (file == NULL) {
        file = fopen("log.txt", "a");
    }
    return file;
}

// Function to write to the singleton instance
void writeLog(const char* message) {
    FILE* instance = getInstance();
    if (instance != NULL) {
        fprintf(instance, "%s\n", message);
    }
}

// Main function to demonstrate the singleton pattern
int main() {
    srand(time(NULL));

    // Simulate multiple log entries
    for (int i = 0; i < 5; i++) {
        char message[100];
        snprintf(message, sizeof(message), "Log entry %d", i);
        writeLog(message);
    }

    // Close the file
    if (file != NULL) {
        fclose(file);
    }

    return 0;
}