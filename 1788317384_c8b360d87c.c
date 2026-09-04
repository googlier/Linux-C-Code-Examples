#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    char data[MAX_LEN];
} String;

String* create_string(const char* str) {
    String* s = (String*)malloc(sizeof(String));
    if (s != NULL) {
        strncpy(s->data, str, MAX_LEN - 1);
        s->data[MAX_LEN - 1] = '\0';
    }
    return s;
}

void destroy_string(String* s) {
    if (s != NULL) {
        free(s);
    }
}

String* concat_strings(String* s1, String* s2) {
    String* result = create_string(s1->data);
    if (result != NULL) {
        strncat(result->data, s2->data, MAX_LEN - strlen(result->data) - 1);
    }
    return result;
}

int main() {
    String* str1 = create_string("Hello, ");
    String* str2 = create_string("World!");
    String* result = concat_strings(str1, str2);

    if (result != NULL) {
        printf("%s\n", result->data);
        destroy_string(result);
    }

    destroy_string(str1);
    destroy_string(str2);

    return 0;
}