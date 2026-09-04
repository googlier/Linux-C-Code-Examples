#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connection_count;
} Database;

Database* getDatabaseInstance() {
    static Database* instance = NULL;
    if (instance == NULL) {
        instance = (Database*)malloc(sizeof(Database));
        instance->connection_count = 0;
    }
    return instance;
}

void connectToDatabase() {
    Database* db = getDatabaseInstance();
    if (db->connection_count < MAX_CONNECTIONS) {
        db->connection_count++;
        printf("Connection established. Total connections: %d\n", db->connection_count);
    } else {
        printf("Max connections reached. Connection failed.\n");
    }
}

void disconnectFromDatabase() {
    Database* db = getDatabaseInstance();
    if (db->connection_count > 0) {
        db->connection_count--;
        printf("Connection closed. Total connections: %d\n", db->connection_count);
    } else {
        printf("No active connections to close.\n");
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        if (rand() % 2 == 0) {
            connectToDatabase();
        } else {
            disconnectFromDatabase();
        }
    }
    return 0;
}