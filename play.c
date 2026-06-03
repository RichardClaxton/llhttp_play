
// will need gcc vigil.c llhttp.c api.c -I./path/to/llhttp -o vigil -luring
// but for this 
// gcc play.c llhttp.c http.c api.c -I. -o play

#include <stdio.h>
#include "llhttp.h"
#include <string.h>

typedef struct {
    char   path[256];
} myHTTPPath;

// Full Request Has finished Parsing
int handleOnMessageComplete(llhttp_t* parser) {
    printf("Message complete!\n");
    return 0;
}

// URL is being parsed, this callback may be called multiple times for the same URL As could be over mutil TCP packets
int handleOnUrl(llhttp_t* parser, const char* at, size_t length) {
    printf("Parsing URL...\n");
    myHTTPPath* pointer_to_my_origial_path = (myHTTPPath*)parser->data;
    size_t current = strlen(pointer_to_my_origial_path->path);
    size_t remaining = sizeof(pointer_to_my_origial_path->path) - current - 1;
    size_t to_copy = length < remaining ? length : remaining;
    memcpy(pointer_to_my_origial_path->path + current, at, to_copy);
    pointer_to_my_origial_path->path[current + to_copy] = '\0';
    return 0;
}

// URL has finished parsing, this callback will be called once per URL
int handleOnUrlComplete(llhttp_t* parser) {
    printf("URL complete!\n");
    llhttp_method_t method = llhttp_get_method(parser);
    myHTTPPath* httpPath = (myHTTPPath*)parser->data;

    printf("Parsed URL: %s\n", httpPath->path);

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
    myHTTPPath my_path = {0}; 
    llhttp_t parser;
    llhttp_settings_t settings;

    llhttp_settings_init(&settings);
    settings.on_message_complete = handleOnMessageComplete;
    settings.on_url = handleOnUrl;
    settings.on_url_complete = handleOnUrlComplete;

    llhttp_init(&parser, HTTP_BOTH, &settings);

    //This is key to allow us to access our custom data structure in the callbacks
    parser.data = &my_path;

    const char* request = "GET /www.this.is.a.test.com HTTP/1.1\r\nHost: example.com\r\n\r\n";

    //This can be called multiple times as data is received over the network, 
    //but for this example we will call it once with the full request
    llhttp_errno_t err = llhttp_execute(&parser, request, strlen(request));

    if (err != HPE_OK) {
        fprintf(stderr, "Error parsing HTTP: %s\n", llhttp_get_error_reason(&parser));
        return 1;
    }

    return 0;
}



