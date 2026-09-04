#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct Database {
    int connections[MAX_CONNECTIONS];
    int count;
    struct Database *instance;
} Database;

Database* getInstance() {
    static Database *instance = NULL;
    if (instance == NULL) {
        instance = (Database*) malloc(sizeof(Database));
        instance->count = 0;
    }
    return instance;
}

void connectToDatabase(int id) {
    Database *db = getInstance();
    if (db->count < MAX_CONNECTIONS) {
        db->connections[db->count++] = id;
        printf("Connected as ID: %d\n", id);
    } else {
        printf("Cannot connect, maximum connections reached.\n");
    }
}

void disconnectFromDatabase(int id) {
    Database *db = getInstance();
    for (int i = 0; i < db->count; i++) {
        if (db->connections[i] == id) {
            db->connections[i] = db->connections[--db->count];
            printf("Disconnected ID: %d\n", id);
            return;
        }
    }
    printf("ID not connected.\n");
}

int main() {
    srand(time(NULL));

    connectToDatabase(rand() % 100);
    connectToDatabase(rand() % 100);
    connectToDatabase(rand() % 100);
    connectToDatabase(rand() % 100);
    connectToDatabase(rand() % 100);
    connectToDatabase(rand() % 100);

    disconnectFromDatabase(rand() % 100);
    disconnectFromDatabase(rand() % 100);
    disconnectFromDatabase(rand() % 100);

    return 0;
}