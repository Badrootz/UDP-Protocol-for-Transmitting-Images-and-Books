#include "helpers.h"
#include "requests.h"
#include "utils.h"

char* get_token(char *response) {
    char* jwt_token_aux = malloc(MAXLEN * sizeof(char));
    char* jwt_token = malloc(MAXLEN * sizeof(char));

    char *token;
    token = strtok(response, "\n");

    while(token != NULL) {
        strcpy(jwt_token_aux, token);
        token = strtok(NULL, "\n");
    }

    JSON_Value *root_value = json_parse_string(jwt_token_aux);
    JSON_Object *obj = json_value_get_object (root_value);

    const char *val  = json_object_get_string (obj, "token");
    strcpy(jwt_token, val);

    json_value_free(root_value);
    free(jwt_token_aux);

    return jwt_token;
}

char *compute_get_request(char *host, char *url, char *query_params,
                          char **cookies, int cookies_count, char* jwt, int access_token, int lib)
{
    char *message = calloc(BUFLEN, sizeof(char));
    char *line = calloc(LINELEN, sizeof(char));

    if (query_params != NULL) {
        sprintf(line, "GET %s?%s HTTP/1.1", url, query_params);
    } else {
        sprintf(line, "GET %s HTTP/1.1", url);
    }
    compute_message(message, line);

    sprintf(line, "Host: %s", host);
    compute_message(message, line);

    if (access_token == 1 && jwt != NULL) {
        sprintf(line, "Authorization: Bearer %s", jwt);
        compute_message(message, line);
    }

    if (lib == 1 && cookies_count > 0 && cookies != NULL) {
        sprintf(line, "Cookie: %s", cookies[cookies_count - 1]);
        compute_message(message, line);
    }

    compute_message(message, "");

    free(line);
    return message;
}


char *compute_post_request(char *host, char *url, char* content_type, char **body_data,
                            int body_data_fields_count,  char* jwt, int access_token)
{
    char *message = calloc(BUFLEN, sizeof(char));
    char *line = calloc(LINELEN, sizeof(char));
    char *body_data_buffer = calloc(LINELEN, sizeof(char));

    sprintf(line, "POST %s HTTP/1.1", url);
    compute_message(message, line);

    sprintf(line, "Host: %s", host);
    compute_message(message, line);

    int len = 0;
    for(int i = 0; i < body_data_fields_count; i++) {
        strcat(body_data_buffer, body_data[i]);
        len += strlen(body_data[i]);
    }

    sprintf(line, "Content-Type: %s", content_type);
    compute_message(message, line);
    sprintf(line, "Content-Length: %d", len);
    compute_message(message, line);

    if (access_token == 1) {
        memset(line, 0, LINELEN);
        sprintf(line, "Authorization: Bearer %s", jwt);
        compute_message(message, line);
    }

    compute_message(message, "");

    memset(line, 0, LINELEN);
    strcat(message, body_data_buffer);

    free(line);
    free(body_data_buffer);
    return message;
}

char *compute_delete_request(char *host, char *url, char *query_params,
                             char **cookies, int cookies_count, char* token)
{
    char *message = calloc(BUFLEN, sizeof(char));
    char *line = calloc(LINELEN, sizeof(char));

    // Method + URL
    if (query_params != NULL) {
        sprintf(line, "DELETE %s?%s HTTP/1.1", url, query_params);
    } else {
        sprintf(line, "DELETE %s HTTP/1.1", url);
    }
    compute_message(message, line);

    // Host
    sprintf(line, "Host: %s", host);
    compute_message(message, line);

    if (token != NULL) {
        sprintf(line, "Authorization: Bearer %s", token);
        compute_message(message, line);
    }

    if (cookies != NULL && cookies_count > 0) {
        sprintf(line, "Cookie: %s", cookies[cookies_count - 1]);
        compute_message(message, line);
    }

    compute_message(message, "");

    free(line);
    return message;
}
