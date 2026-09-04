#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Ensure a class has only one instance, and provide a global point of access to it

// Singleton instance
static FILE* file = NULL;

// Singleton function
FILE* GetSingletonFile() {
    if (file == NULL) {
        file = fopen("log.txt", "a");
        if (file == NULL) {
            printf("Failed to open file\n");
            exit(1);
        }
    }
    return file;
}

// Problem: Generate a random number, write it to a file, and read it back
int main() {
    srand(time(NULL)); // Seed for random number generation
    int randomNumber = rand() % 100; // Generate a random number between 0 and 99

    // Write random number to file
    FILE* file = GetSingletonFile();
    fprintf(file, "%d\n", randomNumber);
    fclose(file);

    // Read random number from file
    FILE* readFile = fopen("log.txt", "r");
    int readNumber;
    fscanf(readFile, "%d", &readNumber);
    fclose(readFile);

    // Verify the read number
    if (readNumber == randomNumber) {
        printf("Random number verified: %d\n", readNumber);
    } else {
        printf("Verification failed\n");
    }

    return 0;
}