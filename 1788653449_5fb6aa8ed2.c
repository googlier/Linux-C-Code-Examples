#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct Connection {
    int id;
    struct Connection *next;
} Connection;

Connection *head = NULL;

Connection* getConnection() {
    static Connection pool[MAX_CONNECTIONS];
    static int index = 0;
    if (index >= MAX_CONNECTIONS) return NULL;
    pool[index].id = index + 1;
    pool[index].next = head;
    head = &pool[index];
    index++;
    return head;
}

void releaseConnection(Connection *conn) {
    Connection *temp = head;
    Connection *prev = NULL;
    while (temp != NULL) {
        if (temp == conn) {
            if (prev == NULL) {
                head = temp->next;
            } else {
                prev->next = temp->next;
            }
            return;
        }
        prev = temp;
        temp = temp->next;
    }
}

int main() {
    srand(time(NULL));
    int randomConnections = rand() % 10 + 1;
    printf("Creating %d random connections\n", randomConnections);

    for (int i = 0; i < randomConnections; i++) {
        Connection *conn = getConnection();
        if (conn != NULL) {
            printf("Connection %d created\n", conn->id);
        } else {
            printf("No available connections\n");
        }
    }

    printf("Releasing all connections\n");
    while (head != NULL) {
        Connection *temp = head;
        head = head->next;
        printf("Connection %d released\n", temp->id);
        free(temp);
    }

    return 0;
}