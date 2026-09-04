#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} DatabaseConnection;

DatabaseConnection* getDatabaseConnection() {
    static DatabaseConnection* instance = NULL;
    if (instance == NULL) {
        instance = (DatabaseConnection*)malloc(sizeof(DatabaseConnection));
        instance->count = 0;
        srand(time(NULL));
    }
    return instance;
}

void connectToDatabase(int connectionId) {
    DatabaseConnection* db = getDatabaseConnection();
    if (db->count < MAX_CONNECTIONS) {
        db->connections[db->count++] = connectionId;
        printf("Connected to database with ID: %d\n", connectionId);
    } else {
        printf("Cannot connect to database, maximum connections reached\n");
    }
}

void disconnectFromDatabase(int connectionId) {
    DatabaseConnection* db = getDatabaseConnection();
    for (int i = 0; i < db->count; i++) {
        if (db->connections[i] == connectionId) {
            for (int j = i; j < db->count - 1; j++) {
                db->connections[j] = db->connections[j + 1];
            }
            db->count--;
            printf("Disconnected from database with ID: %d\n", connectionId);
            return;
        }
    }
    printf("Database connection ID %d not found\n", connectionId);
}

int main() {
    for (int i = 1; i <= 15; i++) {
        connectToDatabase(rand() % 100);
    }
    for (int i = 0; i < 10; i++) {
        disconnectFromDatabase(rand() % 100);
    }
    return 0;
}