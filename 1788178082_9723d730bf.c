#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct Connection {
    int id;
    char* url;
} Connection;

typedef struct ConnectionManager {
    Connection* connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* getConnectionManager() {
    static ConnectionManager instance = { .count = 0 };
    return &instance;
}

Connection* createConnection(int id, char* url) {
    ConnectionManager* manager = getConnectionManager();
    if (manager->count >= MAX_CONNECTIONS) return NULL;
    Connection* conn = (Connection*)malloc(sizeof(Connection));
    conn->id = id;
    conn->url = (char*)malloc(strlen(url) + 1);
    strcpy(conn->url, url);
    manager->connections[manager->count++] = conn;
    return conn;
}

void freeConnection(Connection* conn) {
    if (conn) {
        free(conn->url);
        free(conn);
    }
}

void freeAllConnections() {
    ConnectionManager* manager = getConnectionManager();
    for (int i = 0; i < manager->count; i++) {
        freeConnection(manager->connections[i]);
    }
    manager->count = 0;
}

// Problem: Implement a simple URL shortener using a singleton connection manager
// Generate a random 6-character alphanumeric code for each URL
// Store the mappings in the connection manager
// Retrieve the original URL using the short code

int main() {
    Connection* conn1 = createConnection(1, "https://example.com");
    Connection* conn2 = createConnection(2, "https://example.org");

    // Simulate user input for short code
    char inputCode[7];
    printf("Enter short code: ");
    scanf("%6s", inputCode);

    ConnectionManager* manager = getConnectionManager();
    for (int i = 0; i < manager->count; i++) {
        if (strcmp(manager->connections[i]->url, inputCode) == 0) {
            printf("Original URL: %s\n", manager->connections[i]->url);
            freeConnection(manager->connections[i]);
            manager->count--;
            break;
        }
    }

    freeAllConnections();
    return 0;
}