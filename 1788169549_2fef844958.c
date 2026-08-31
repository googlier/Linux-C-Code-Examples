#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE* log_file = NULL;

FILE* GetLogFile() {
    if (log_file == NULL) {
        log_file = fopen("app.log", "a");
        if (log_file == NULL) {
            perror("Failed to open log file");
            exit(EXIT_FAILURE);
        }
    }
    return log_file;
}

void LogMessage(const char* message) {
    FILE* file = GetLogFile();
    fprintf(file, "%s\n", message);
    fclose(file);
}

// Strategy Design Pattern
typedef struct {
    void (*Execute)(void);
} Strategy;

void StrategyA(void) {
    printf("Executing Strategy A\n");
    LogMessage("Executing Strategy A");
}

void StrategyB(void) {
    printf("Executing Strategy B\n");
    LogMessage("Executing Strategy B");
}

void ExecuteStrategy(Strategy* strategy) {
    strategy->Execute();
}

// Main Function
int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Strategy strategies[] = {
        {StrategyA},
        {StrategyB}
    };

    ExecuteStrategy(&strategies[choice]);

    return 0;
}