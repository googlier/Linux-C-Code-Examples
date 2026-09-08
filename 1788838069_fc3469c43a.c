#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct Database {
    int connections[MAX_CONNECTIONS];
    int count;
} Database;

Database* getInstance() {
    static Database instance;
    if (instance.count == 0) {
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            instance.connections[i] = 0;
        }
        instance.count = 0;
    }
    return &instance;
}

void connect() {
    Database* db = getInstance();
    if (db->count < MAX_CONNECTIONS) {
        db->connections[db->count++] = 1;
        printf("Connection established\n");
    } else {
        printf("Maximum connections reached\n");
    }
}

void disconnect() {
    Database* db = getInstance();
    if (db->count > 0) {
        db->connections[--db->count] = 0;
        printf("Connection closed\n");
    } else {
        printf("No connections to close\n");
    }
}

int main() {
    srand(time(0));

    for (int i = 0; i < 15; i++) {
        if (rand() % 2 == 0) {
            connect();
        } else {
            disconnect();
        }
    }

    return 0;
}