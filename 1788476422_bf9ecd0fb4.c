#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STRING_LENGTH 100

typedef struct {
    char data[MAX_STRING_LENGTH];
} StringHolder;

void initializeStringHolder(StringHolder *holder, const char *initialData) {
    strncpy(holder->data, initialData, MAX_STRING_LENGTH - 1);
    holder->data[MAX_STRING_LENGTH - 1] = '\0';
}

void appendString(StringHolder *holder, const char *appendData) {
    int currentLength = strlen(holder->data);
    int newLength = currentLength + strlen(appendData);
    if (newLength < MAX_STRING_LENGTH) {
        strcat(holder->data, appendData);
    } else {
        holder->data[currentLength - 1] = '\0';
    }
}

void printStringHolder(const StringHolder *holder) {
    printf("%s\n", holder->data);
}

int main() {
    srand(time(NULL));
    StringHolder holder;
    initializeStringHolder(&holder, "Hello");

    for (int i = 0; i < 10; i++) {
        char buffer[MAX_STRING_LENGTH];
        snprintf(buffer, MAX_STRING_LENGTH, " %d", rand() % 100);
        appendString(&holder, buffer);
    }

    printStringHolder(&holder);

    return 0;
}