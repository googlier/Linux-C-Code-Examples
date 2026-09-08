#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 5
typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* getConnectionManager() {
    static ConnectionManager instance;
    static int initialized = 0;
    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }
    return &instance;
}

void connect(ConnectionManager* cm, int id) {
    if (cm->count < MAX_CONNECTIONS) {
        cm->connections[cm->count++] = id;
    } else {
        printf("Connection limit reached\n");
    }
}

void disconnect(ConnectionManager* cm, int id) {
    for (int i = 0; i < cm->count; i++) {
        if (cm->connections[i] == id) {
            cm->connections[i] = cm->connections[--cm->count];
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    ConnectionManager* cm = getConnectionManager();

    for (int i = 0; i < 10; i++) {
        int id = rand() % 100;
        connect(cm, id);
        printf("Connected: %d\n", id);
    }

    for (int i = 0; i < 5; i++) {
        int id = rand() % 100;
        disconnect(cm, id);
        printf("Disconnected: %d\n", id);
    }

    return 0;
}