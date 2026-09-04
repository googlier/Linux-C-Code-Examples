#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct Database {
    int connections[MAX_CONNECTIONS];
    int count;
} Database;

Database* getDatabaseInstance() {
    static Database* instance = NULL;
    if (instance == NULL) {
        instance = (Database*)malloc(sizeof(Database));
        instance->count = 0;
    }
    return instance;
}

int connectToDatabase() {
    Database* db = getDatabaseInstance();
    if (db->count < MAX_CONNECTIONS) {
        db->connections[db->count++] = 1;
        return 1;
    }
    return -1;
}

void disconnectFromDatabase() {
    Database* db = getDatabaseInstance();
    if (db->count > 0) {
        db->connections[--db->count] = 0;
    }
}

int main() {
    srand(time(NULL));
    int operations = rand() % 10 + 5; // Random number of operations between 5 and 14

    for (int i = 0; i < operations; i++) {
        if (rand() % 2 == 0) {
            if (connectToDatabase() == 1) {
                printf("Connected to database\n");
            } else {
                printf("Failed to connect to database\n");
            }
        } else {
            disconnectFromDatabase();
            printf("Disconnected from database\n");
        }
    }

    return 0;
}