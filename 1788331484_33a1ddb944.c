#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 256

typedef struct {
    char* data;
    size_t size;
} String;

String* create_string(const char* str) {
    String* new_string = (String*)malloc(sizeof(String));
    new_string->data = strdup(str);
    new_string->size = strlen(str);
    return new_string;
}

void destroy_string(String* str) {
    free(str->data);
    free(str);
}

String* concatenate_strings(String* str1, String* str2) {
    String* new_string = (String*)malloc(sizeof(String));
    new_string->data = (char*)malloc((str1->size + str2->size + 1) * sizeof(char));
    strcpy(new_string->data, str1->data);
    strcat(new_string->data, str2->data);
    new_string->size = str1->size + str2->size;
    return new_string;
}

int main() {
    String* str1 = create_string("Hello, ");
    String* str2 = create_string("World!");
    String* result = concatenate_strings(str1, str2);
    printf("%s\n", result->data);
    destroy_string(result);
    destroy_string(str1);
    destroy_string(str2);
    return 0;
}