#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct Connection {
    int id;
    struct Connection *next;
} Connection;

Connection *head = NULL;
int connection_count = 0;

Connection* getConnection() {
    if (connection_count < MAX_CONNECTIONS) {
        Connection *new_conn = (Connection*)malloc(sizeof(Connection));
        new_conn->id = connection_count++;
        new_conn->next = head;
        head = new_conn;
        return new_conn;
    } else {
        printf("Maximum connections reached\n");
        return NULL;
    }
}

void releaseConnection(Connection *conn) {
    if (conn == head) {
        head = head->next;
        free(conn);
    } else {
        Connection *temp = head;
        while (temp->next != conn) {
            temp = temp->next;
        }
        temp->next = conn->next;
        free(conn);
    }
    connection_count--;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        Connection *conn = getConnection();
        if (conn != NULL) {
            printf("Connection %d obtained\n", conn->id);
        }
    }

    for (int i = 0; i < 5; i++) {
        Connection *conn = getConnection();
        if (conn != NULL) {
            printf("Connection %d obtained\n", conn->id);
        }
    }

    while (head != NULL) {
        Connection *conn = head;
        releaseConnection(conn);
        printf("Connection %d released\n", conn->id);
    }

    return 0;
}