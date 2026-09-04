#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    char* data;
    int length;
} String;

void initString(String* str, const char* init) {
    str->data = (char*)malloc((strlen(init) + 1) * sizeof(char));
    strcpy(str->data, init);
    str->length = strlen(init);
}

void freeString(String* str) {
    free(str->data);
    str->data = NULL;
    str->length = 0;
}

void append(String* str, const char* appendStr) {
    str->data = (char*)realloc(str->data, (str->length + strlen(appendStr) + 1) * sizeof(char));
    strcat(str->data, appendStr);
    str->length += strlen(appendStr);
}

int main() {
    String str;
    initString(&str, "Hello, ");

    char buffer[MAX_LEN];
    printf("Enter your name: ");
    fgets(buffer, MAX_LEN, stdin);

    buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
    append(&str, buffer);
    append(&str, "! Welcome to the world of C programming.");

    printf("%s\n", str.data);

    freeString(&str);
    return 0;
}