#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

typedef struct {
    char* data;
} String;

String* create_string(const char* initial_data) {
    String* new_string = (String*)malloc(sizeof(String));
    new_string->data = strdup(initial_data);
    return new_string;
}

void destroy_string(String* str) {
    if (str) {
        free(str->data);
        free(str);
    }
}

String* concat_strings(String* str1, String* str2) {
    String* result = create_string("");
    strcat(result->data, str1->data);
    strcat(result->data, str2->data);
    return result;
}

int main() {
    String* str1 = create_string("Hello, ");
    String* str2 = create_string("World!");

    String* result = concat_strings(str1, str2);
    printf("%s\n", result->data);

    destroy_string(str1);
    destroy_string(str2);
    destroy_string(result);

    return 0;
}