#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    char *data;
    int length;
} String;

String *create_string(const char *str) {
    String *s = (String *)malloc(sizeof(String));
    s->data = strdup(str);
    s->length = strlen(str);
    return s;
}

void destroy_string(String *s) {
    free(s->data);
    free(s);
}

void reverse_string(String *s) {
    for (int i = 0; i < s->length / 2; i++) {
        char temp = s->data[i];
        s->data[i] = s->data[s->length - i - 1];
        s->data[s->length - i - 1] = temp;
    }
}

int main() {
    String *str = create_string("Hello, World!");
    reverse_string(str);
    printf("%s\n", str->data);
    destroy_string(str);
    return 0;
}