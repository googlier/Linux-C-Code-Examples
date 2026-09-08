#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

typedef struct {
    char *data;
    int length;
} String;

String* create_string(const char *initial_data) {
    String *new_string = (String*)malloc(sizeof(String));
    new_string->data = strdup(initial_data);
    new_string->length = strlen(initial_data);
    return new_string;
}

void destroy_string(String *string) {
    free(string->data);
    free(string);
}

String* concatenate_strings(String *str1, String *str2) {
    String *result = create_string(str1->data);
    result->data = realloc(result->data, (result->length + str2->length + 1) * sizeof(char));
    strcat(result->data, str2->data);
    result->length = strlen(result->data);
    return result;
}

int main() {
    String *str1 = create_string("Hello, ");
    String *str2 = create_string("World!");
    String *result = concatenate_strings(str1, str2);
    printf("%s\n", result->data);
    destroy_string(str1);
    destroy_string(str2);
    destroy_string(result);
    return 0;
}