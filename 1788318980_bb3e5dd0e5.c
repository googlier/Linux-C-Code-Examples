#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct DatabaseConnection {
    int id;
} DatabaseConnection;

DatabaseConnection* getDatabaseConnection() {
    static DatabaseConnection* instance = NULL;
    static int count = 0;

    if (instance == NULL && count < MAX_CONNECTIONS) {
        instance = (DatabaseConnection*)malloc(sizeof(DatabaseConnection));
        instance->id = rand() % 1000;
        count++;
    }

    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing Strategy A\n");
}

void strategyB(void) {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = {strategyA, strategyB};

void executeStrategy(int choice) {
    if (choice >= 0 && choice < 2) {
        strategies[choice]();
    } else {
        printf("Invalid strategy choice\n");
    }
}

int main() {
    srand(time(NULL));

    // Singleton Usage
    DatabaseConnection* dbConnection = getDatabaseConnection();
    printf("Database Connection ID: %d\n", dbConnection->id);

    // Strategy Usage
    int choice = rand() % 2;
    executeStrategy(choice);

    return 0;
}