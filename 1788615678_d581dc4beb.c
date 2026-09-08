#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE* logFile = NULL;

FILE* GetLogger() {
    if (logFile == NULL) {
        logFile = fopen("app.log", "a");
        if (logFile == NULL) {
            fprintf(stderr, "Failed to open log file\n");
            exit(1);
        }
    }
    return logFile;
}

void LogMessage(const char* message) {
    FILE* logger = GetLogger();
    fprintf(logger, "%s\n", message);
    fflush(logger);
}

int main() {
    srand(time(NULL));

    int secretNumber = rand() % 100 + 1;
    int guess = 0;
    int attempts = 0;

    LogMessage("Game started");

    while (guess != secretNumber) {
        printf("Guess a number between 1 and 100: ");
        scanf("%d", &guess);
        attempts++;

        if (guess < secretNumber) {
            printf("Too low!\n");
        } else if (guess > secretNumber) {
            printf("Too high!\n");
        } else {
            printf("Congratulations! You guessed the number in %d attempts.\n", attempts);
        }
    }

    LogMessage("Game ended");
    fclose(logFile);

    return 0;
}