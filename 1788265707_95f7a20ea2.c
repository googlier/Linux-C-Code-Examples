#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 100

typedef struct {
    char* data;
    int length;
} String;

void initString(String* str, const char* initialData) {
    str->length = strlen(initialData);
    str->data = (char*)malloc((str->length + 1) * sizeof(char));
    strcpy(str->data, initialData);
}

void freeString(String* str) {
    free(str->data);
    str->data = NULL;
    str->length = 0;
}

void appendString(String* str, const char* additionalData) {
    int newLength = str->length + strlen(additionalData);
    str->data = (char*)realloc(str->data, (newLength + 1) * sizeof(char));
    strcat(str->data, additionalData);
    str->length = newLength;
}

void reverseString(String* str) {
    for (int i = 0; i < str->length / 2; i++) {
        char temp = str->data[i];
        str->data[i] = str->data[str->length - i - 1];
        str->data[str->length - i - 1] = temp;
    }
}

int main() {
    String myString;
    initString(&myString, "Hello, World!");

    appendString(&myString, " Welcome to C Programming!");
    printf("Original String: %s\n", myString.data);

    reverseString(&myString);
    printf("Reversed String: %s\n", myString.data);

    freeString(&myString);
    return 0;
}