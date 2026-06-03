
// will need gcc vigil.c llhttp.c api.c -I./path/to/llhttp -o vigil -luring
// but for this 
// gcc play.c llhttp.c http.c api.c -I. -o play

#include <stdio.h>
#include "llhttp.h"
#include <string.h>

int handleOnMessageComplete(llhttp_t* parser) {
    printf("Message complete!\n");
    return 0;
}

int handleOnUrlComplete(llhttp_t* parser) {
    printf("URL complete!\n");
    llhttp_method_t method = llhttp_get_method(parser);
    printf("HTTP Method: %d\n", method);

    switch (method) {
        case HTTP_GET:
            printf("Handling GET request\n");
            break;
        case HTTP_POST:
            printf("Handling POST request\n");
            break;
        default:
            printf("Handling other HTTP method\n");
    }
    
    return 0;
}



int main() {
    llhttp_t parser;
    llhttp_settings_t settings;

    llhttp_settings_init(&settings);
    settings.on_message_complete = handleOnMessageComplete;
    settings.on_url_complete = handleOnUrlComplete;

    llhttp_init(&parser, HTTP_BOTH, &settings);

    const char* request = "GET / HTTP/1.1\r\nHost: example.com\r\n\r\n";
    llhttp_errno_t err = llhttp_execute(&parser, request, strlen(request));

    if (err != HPE_OK) {
        fprintf(stderr, "Error parsing HTTP: %s\n", llhttp_get_error_reason(&parser));
        return 1;
    }

    return 0;
}



