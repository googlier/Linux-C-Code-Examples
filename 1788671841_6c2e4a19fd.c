#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Singleton Design Pattern
static FILE *logFile = NULL;

FILE* getLogFile() {
    if (logFile == NULL) {
        logFile = fopen("app.log", "w");
        if (logFile == NULL) {
            perror("Error opening log file");
            exit(EXIT_FAILURE);
        }
    }
    return logFile;
}

void logMessage(const char* message) {
    FILE* file = getLogFile();
    fprintf(file, "%s\n", message);
    fclose(file);
}

void generateRandomProblem() {
    int a = rand() % 100;
    int b = rand() % 100;
    printf("What is the sum of %d and %d?\n", a, b);
    int answer;
    scanf("%d", &answer);
    if (answer == a + b) {
        logMessage("Correct!");
    } else {
        logMessage("Wrong!");
    }
}

int main() {
    srand(time(NULL));
    generateRandomProblem();
    return 0;
}