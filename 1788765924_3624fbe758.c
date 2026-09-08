#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} DatabaseConnection;

DatabaseConnection* getDatabaseConnection() {
    static DatabaseConnection instance = { {0}, 0 };
    return &instance;
}

void connectToDatabase(int id) {
    DatabaseConnection* db = getDatabaseConnection();
    if (db->count < MAX_CONNECTIONS) {
        db->connections[db->count++] = id;
        printf("Connected to database with ID: %d\n", id);
    } else {
        printf("Database connection limit reached\n");
    }
}

void disconnectFromDatabase(int id) {
    DatabaseConnection* db = getDatabaseConnection();
    for (int i = 0; i < db->count; i++) {
        if (db->connections[i] == id) {
            db->connections[i] = db->connections[--db->count];
            printf("Disconnected from database with ID: %d\n", id);
            return;
        }
    }
    printf("Database connection with ID %d not found\n", id);
}

int main() {
    srand(time(NULL));
    int ids[5];
    for (int i = 0; i < 5; i++) {
        ids[i] = rand() % 100;
        connectToDatabase(ids[i]);
    }

    for (int i = 0; i < 5; i++) {
        disconnectFromDatabase(ids[i]);
    }

    return 0;
}