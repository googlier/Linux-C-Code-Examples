#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* ConnectionManager_getInstance() {
    static ConnectionManager instance;
    static int initialized = 0;

    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }

    return &instance;
}

int ConnectionManager_getConnection() {
    ConnectionManager* instance = ConnectionManager_getInstance();
    if (instance->count < MAX_CONNECTIONS) {
        return instance->connections[instance->count++];
    }
    return -1;
}

void ConnectionManager_releaseConnection(int connection) {
    ConnectionManager* instance = ConnectionManager_getInstance();
    for (int i = 0; i < instance->count; i++) {
        if (instance->connections[i] == connection) {
            instance->connections[i] = instance->connections[--instance->count];
            return;
        }
    }
}

// Problem: Implement a simple URL shortener using the Singleton Design Pattern to manage connections to a database

typedef struct {
    char* url;
} URLShortener;

URLShortener* URLShortener_getInstance() {
    static URLShortener instance;
    static int initialized = 0;

    if (!initialized) {
        instance.url = NULL;
        initialized = 1;
    }

    return &instance;
}

void URLShortener_setURL(char* url) {
    URLShortener* instance = URLShortener_getInstance();
    instance->url = url;
}

char* URLShortener_getURL() {
    URLShortener* instance = URLShortener_getInstance();
    return instance->url;
}

int main() {
    srand(time(NULL));
    int connection = ConnectionManager_getConnection();
    if (connection != -1) {
        URLShortener_setURL("https://example.com");
        printf("URL: %s\n", URLShortener_getURL());
        ConnectionManager_releaseConnection(connection);
    } else {
        printf("No available connections\n");
    }
    return 0;
}