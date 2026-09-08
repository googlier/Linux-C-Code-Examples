#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int instance = 0;
static FILE* file = NULL;

FILE* getSingletonFile() {
    if (instance == 0) {
        file = fopen("log.txt", "w");
        if (file == NULL) {
            perror("Failed to open file");
            exit(EXIT_FAILURE);
        }
        instance = 1;
    }
    return file;
}

void logMessage(const char* message) {
    FILE* file = getSingletonFile();
    fprintf(file, "%s\n", message);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 5; i++) {
        int randomNumber = rand() % 100;
        logMessage("Random Number: ");
        logMessage((char*)randomNumber);
    }

    return 0;
}