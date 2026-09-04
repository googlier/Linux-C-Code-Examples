#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LEN 100

typedef struct {
    char *data;
    int size;
} String;

String *create_string(const char *str) {
    String *s = (String *)malloc(sizeof(String));
    s->size = strlen(str);
    s->data = (char *)malloc((s->size + 1) * sizeof(char));
    strcpy(s->data, str);
    return s;
}

void destroy_string(String *s) {
    free(s->data);
    free(s);
}

void string_append(String *s, const char *str) {
    int new_size = s->size + strlen(str);
    s->data = (char *)realloc(s->data, (new_size + 1) * sizeof(char));
    strcpy(s->data + s->size, str);
    s->size = new_size;
}

void print_string(const String *s) {
    printf("%s\n", s->data);
}

int main() {
    String *str = create_string("Hello, ");
    string_append(str, "World!");
    print_string(str);
    destroy_string(str);
    return 0;
}