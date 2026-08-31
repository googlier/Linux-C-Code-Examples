#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* Singleton(void* (*creator)()) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = creator();
    }
    return instance;
}

void* createLogger() {
    return (void*)malloc(sizeof(char)*100);
}

void logMessage(void* logger, const char* message) {
    char* log = (char*)logger;
    snprintf(log, 100, "Log: %s", message);
    printf("%s\n", log);
}

int main() {
    srand(time(NULL));
    void* logger = Singleton(createLogger);
    logMessage(logger, "Application started");
    int randomValue = rand() % 100;
    logMessage(logger, "Random value generated: %d", randomValue);
    return 0;
}