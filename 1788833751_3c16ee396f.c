#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* SingletonCreate(void (*CreateFunc)()) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = CreateFunc();
    }
    return instance;
}

void* CreateLogger() {
    void* logger = malloc(sizeof(void*));
    return logger;
}

void LoggerLog(void* logger, const char* message) {
    printf("Log: %s\n", message);
}

void* FactoryCreate(void (*CreateFunc)()) {
    return CreateFunc();
}

void* CreateDatabase() {
    void* database = malloc(sizeof(void*));
    return database;
}

void DatabaseConnect(void* database) {
    printf("Database connected\n");
}

void* BridgeCreate(void* highLevel, void* lowLevel) {
    void* bridge = malloc(sizeof(void*));
    return bridge;
}

void BridgeSetLowLevel(void* bridge, void* lowLevel) {
    // Set low-level component
}

void BridgeSetHighLevel(void* bridge, void* highLevel) {
    // Set high-level component
}

int main() {
    srand(time(NULL));

    void* logger = SingletonCreate(CreateLogger);
    LoggerLog(logger, "Application started");

    void* database = FactoryCreate(CreateDatabase);
    DatabaseConnect(database);

    void* highLevel = malloc(sizeof(void*));
    void* lowLevel = malloc(sizeof(void*));
    void* bridge = BridgeCreate(highLevel, lowLevel);
    BridgeSetHighLevel(bridge, highLevel);
    BridgeSetLowLevel(bridge, lowLevel);

    LoggerLog(logger, "Application ended");
    free(logger);
    free(database);
    free(bridge);
    free(highLevel);
    free(lowLevel);

    return 0;
}