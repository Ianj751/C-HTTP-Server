#pragma once

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
/*
     HTTP/1.1 200 OK
     Date: Mon, 27 Jul 2009 12:28:53 GMT
     Server: Apache
     Last-Modified: Wed, 22 Jul 2009 19:15:56 GMT
     ETag: "34aa387-d-1568eb00"
     Accept-Ranges: bytes
     Content-Length: 51
     Vary: Accept-Encoding
     Content-Type: text/plain

     Hello World! My payload includes a trailing CRLF.
 */

typedef struct {
    char* method;        // line like GET or POST
    char* httpVersion;   // this app only supports 1.1
    uint16_t status;     // 100 - 599,
    char** headerLines;  // stored as an array of lines at the moment (e.g.[ "Accept-Ranges: bytes","Content-Length: 51"])
    char* body;

} HttpResponse;

/**
 * Method SP Request-URI SP HTTP-Version CRLF
 * *(( general-heade | request-header | entity-header ) CRLF) CRLF
 * Body
 */

typedef struct {
    char* method;
    char* requestURI;
    char* httpVersion;
    char** headers;
    char* body;

} HttpRequest;

enum Methods {
    GET,
    HEAD,
    OPTIONS,
    TRACE,
    PUT,
    DELETE,
    POST,
    PATCH,
    CONNECT
};
/*
    Return pointer to a valid struct if valid request for application
    Returns NULL if unable to create struct
*/
HttpRequest* validateRequest(char httpRequest[]);
HttpResponse dispatchRequest(HttpRequest request);

// start_server -gets a request-> validateRequest -validatedRequest-> dispatcher -> given handler -response -> client