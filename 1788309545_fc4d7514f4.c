#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 10
typedef struct {
    int connection_count;
    int connections[MAX_CONNECTIONS];
} Database;

Database* getDatabaseInstance() {
    static Database* instance = NULL;
    if (instance == NULL) {
        instance = (Database*)malloc(sizeof(Database));
        instance->connection_count = 0;
    }
    return instance;
}

void connectToDatabase(int id) {
    Database* db = getDatabaseInstance();
    if (db->connection_count < MAX_CONNECTIONS) {
        db->connections[db->connection_count] = id;
        db->connection_count++;
    } else {
        printf("Database is full\n");
    }
}

void disconnectFromDatabase(int id) {
    Database* db = getDatabaseInstance();
    int i;
    for (i = 0; i < db->connection_count; i++) {
        if (db->connections[i] == id) {
            db->connections[i] = db->connections[db->connection_count - 1];
            db->connection_count--;
            break;
        }
    }
    if (i == db->connection_count) {
        printf("Connection not found\n");
    }
}

int main() {
    srand(time(NULL));
    int id;
    for (int i = 0; i < 15; i++) {
        id = rand() % 100;
        connectToDatabase(id);
        if (rand() % 2 == 0) {
            disconnectFromDatabase(id);
        }
    }
    return 0;
}