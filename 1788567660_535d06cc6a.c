#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct {
    char* data;
    int length;
} String;

String* create_string(const char* input) {
    String* str = (String*)malloc(sizeof(String));
    str->length = strlen(input);
    str->data = (char*)malloc((str->length + 1) * sizeof(char));
    strcpy(str->data, input);
    return str;
}

void destroy_string(String* str) {
    free(str->data);
    free(str);
}

char* reverse_string(String* str) {
    char* reversed = (char*)malloc((str->length + 1) * sizeof(char));
    for (int i = 0; i < str->length; i++) {
        reversed[i] = str->data[str->length - i - 1];
    }
    reversed[str->length] = '\0';
    return reversed;
}

int main() {
    String* input = create_string("hello world");
    char* reversed = reverse_string(input);
    printf("Original: %s\n", input->data);
    printf("Reversed: %s\n", reversed);
    destroy_string(input);
    free(reversed);
    return 0;
}