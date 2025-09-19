#include "../include/util.h"
/*
 * @param src the null terminated string from which to copy
 * @param charToFind character to end copy at (exclusive)
 * @param dest string to copy into
 * @returns index the character was found at
 */
int copyUntilChar(char src[], char charToFind, char dest[]) {
    int firstIndex = 0;

    for (int i = 0; src[i] != '\0' && src[i] != charToFind; ++i) {
        firstIndex++;
    }
    strncpy(dest, src, firstIndex);
    dest[firstIndex] = '\0';
    return firstIndex;
}

HttpRequest* validateRequest(char httpRequest[]) {
    char methodNames[][8] = {"GET",
                             "HEAD",
                             "OPTIONS",
                             "TRACE",
                             "PUT",
                             "DELETE",
                             "POST",
                             "PATCH",
                             "CONNECT"};
    HttpRequest* req = malloc(sizeof(HttpRequest));

    char method[strlen(httpRequest)];
    int n = copyUntilChar(httpRequest, ' ', method);  // longest method is connect and options, both 7 chars

    bool isValidMethod = false;
    for (int i = 0; i < 8; ++i) {
        if (strcmp(method, methodNames[i]) == 0) {
            isValidMethod = true;
            break;
        }
    }
    if (!isValidMethod) {
        return NULL;
    }
    strcpy(req->method, method);

    httpRequest += n + 1;  // dont need the method anymore
    char uri[strlen(httpRequest)];
    n = copyUntilChar(httpRequest, ' ', uri);
    strcpy(req->requestURI, uri);

    httpRequest += n + 1;  // dont need the uri anymore
    char httpVersion[strlen(httpRequest)];
    n = copyUntilChar(httpRequest, '\r', httpVersion);
    strcpy(req->httpVersion, httpVersion);

    // TODO: Get headers and Body
}