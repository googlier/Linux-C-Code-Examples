#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    int is_connected;
} Connection;

static Connection connections[MAX_CONNECTIONS];
static Connection* instance = NULL;

Connection* getConnection() {
    if (instance == NULL) {
        instance = connections;
        instance->id = 0;
        instance->is_connected = 1;
    }
    return instance;
}

void releaseConnection() {
    if (instance != NULL) {
        instance->is_connected = 0;
        instance = NULL;
    }
}

// Problem: Implement a simple connection pool using the Singleton pattern to manage a limited number of connections.
// The pool should provide a way to get a connection and release it when done.

int main() {
    srand(time(NULL));
    int choice;

    while (1) {
        printf("1. Get Connection\n2. Release Connection\n3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (getConnection()->is_connected) {
                    printf("Connection %d is now in use.\n", getConnection()->id);
                } else {
                    printf("No available connections.\n");
                }
                break;
            case 2:
                if (!getConnection()->is_connected) {
                    printf("Connection %d is now available.\n", getConnection()->id);
                } else {
                    printf("No connection to release.\n");
                }
                releaseConnection();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}