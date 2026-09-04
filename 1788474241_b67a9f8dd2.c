#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    char data[MAX_LEN];
} Message;

typedef struct {
    Message message;
    void (*send)(Message);
} MessageSender;

void sendEmail(Message message) {
    printf("Sending email: %s\n", message.data);
}

void sendSMS(Message message) {
    printf("Sending SMS: %s\n", message.data);
}

void send(MessageSender sender) {
    sender.send(sender.message);
}

int main() {
    Message msg;
    strcpy(msg.data, "Hello, world!");

    MessageSender senderEmail = {msg, sendEmail};
    MessageSender senderSMS = {msg, sendSMS};

    send(senderEmail);
    send(senderSMS);

    return 0;
}