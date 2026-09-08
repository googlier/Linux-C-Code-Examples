#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

typedef struct {
    char *message;
} Message;

typedef struct {
    Message *message;
    void (*send)(Message*);
} Sender;

void sendToConsole(Message *msg) {
    printf("Sending message: %s\n", msg->message);
}

void sendToEmail(Message *msg) {
    printf("Sending email with message: %s\n", msg->message);
}

Sender *createSender(const char *type) {
    if (strcmp(type, "Console") == 0) {
        Sender *s = (Sender*)malloc(sizeof(Sender));
        s->message = (Message*)malloc(sizeof(Message));
        s->message->message = (char*)malloc(MAX_LENGTH);
        strcpy(s->message->message, "Hello from Console");
        s->send = sendToConsole;
        return s;
    } else if (strcmp(type, "Email") == 0) {
        Sender *s = (Sender*)malloc(sizeof(Sender));
        s->message = (Message*)malloc(sizeof(Message));
        s->message->message = (char*)malloc(MAX_LENGTH);
        strcpy(s->message->message, "Hello from Email");
        s->send = sendToEmail;
        return s;
    } else {
        return NULL;
    }
}

void destroySender(Sender *s) {
    free(s->message->message);
    free(s->message);
    free(s);
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Sender *s;
    if (choice == 0) {
        s = createSender("Console");
    } else {
        s = createSender("Email");
    }

    s->send(s->message);

    destroySender(s);

    return 0;
}