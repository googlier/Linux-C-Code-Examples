#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct {
    char *data;
    int length;
} String;

String *create_string(const char *initial_data) {
    String *str = (String *)malloc(sizeof(String));
    str->data = strdup(initial_data);
    str->length = strlen(initial_data);
    return str;
}

void destroy_string(String *str) {
    free(str->data);
    free(str);
}

String *concatenate(String *s1, String *s2) {
    String *result = (String *)malloc(sizeof(String));
    result->data = (char *)malloc(s1->length + s2->length + 1);
    strcpy(result->data, s1->data);
    strcat(result->data, s2->data);
    result->length = s1->length + s2->length;
    return result;
}

int main() {
    srand(time(NULL));
    String *s1 = create_string("Hello, ");
    String *s2 = create_string("World!");
    String *result = concatenate(s1, s2);
    printf("%s\n", result->data);
    destroy_string(s1);
    destroy_string(s2);
    destroy_string(result);
    return 0;
}