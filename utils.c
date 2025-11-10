#include "utils.h"

bool check_number(char* string) {
    for(int i = 0; i < strlen(string); i++)
         if (string[i] < 48 || string[i] > 57)
            return false;
    return true;
}

bool check_credentials(char* string) {
    for (int i = 0; i < strlen(string); i++) {
        char c = string[i];
        if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '_' || c == '-' || c == '.' || c == '@')) {
            return false;
        }
    }
    return true;
}

char* get_cookie(char* response) {
    char* token = strstr(response, "Set-Cookie: ");
    char* cookie = malloc(MAXLEN);

    if (token != NULL) {
        token += strlen("Set-Cookie: ");
        token = strtok(token, ";");
        strcpy(cookie, token);
    } else {
        strcpy(cookie, "ERROR!");
    }

    return cookie;
}

char* parseResponse(char* response) {
    char* aux = malloc(strlen(response) + 1);
    strcpy(aux, response);

    char* code = malloc(4);

    char* token = strstr(aux, "HTTP/1.1 ");
    strncpy(code, token + 9, 3);
    code[3] = '\0';
    
    free(aux);
    return code;
}

char* login_admin(int sockfd) {
    char *message;
    char *response;

    char username[MAXLEN];
    char password[MAXLEN];

    printf("username=");
    fgets(username, MAXLEN, stdin);
    username[strcspn(username, "\n")] = '\0';

    printf("password=");
    fgets(password, MAXLEN, stdin);
    password[strcspn(password, "\n")] = '\0';

    if (!check_credentials(username)) {
        printf("ERROR! Username invalid.\n");
        return NULL;
    }

    JSON_Value *json_value = json_value_init_object();
    JSON_Object *json_object = json_value_get_object(json_value);
    json_object_set_string(json_object, "username", username);
    json_object_set_string(json_object, "password", password);
    char *payload = json_serialize_to_string(json_value);

    message = calloc(BUFLEN, sizeof(char));
    char line[LINELEN];

    sprintf(message, "POST /api/v1/tema/admin/login HTTP/1.1\r\n");

    sprintf(line, "Host: %s\r\n", HOST);
    strcat(message, line);

    sprintf(line, "Content-Type: application/json\r\n");
    strcat(message, line);

    sprintf(line, "Content-Length: %ld\r\n", strlen(payload));
    strcat(message, line);

    strcat(message, "\r\n");
    strcat(message, payload);

    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);

    char *code = parseResponse(response);

    if (strncmp(code, "200", 3) == 0) {
        printf("SUCCESS: Admin autentificat cu succes\n");
    } else {
        printf("ERROR: Username sau parola incorecta\n");
        free(payload); free(code); free(message); free(response);
        return NULL;
    }

    char* cookie = get_cookie(response);

    free(payload);
    free(code);
    free(message);
    free(response);

    return cookie;
}

void add_user(int sockfd, char* command, char** cookies, int cookies_count) {
    char *response;

    char username[MAXLEN];
    char password[MAXLEN];

    printf("username=");
    fgets(username, MAXLEN, stdin);
    username[strcspn(username, "\n")] = '\0';

    printf("password=");
    fgets(password, MAXLEN, stdin);
    password[strcspn(password, "\n")] = '\0';

    if (!check_credentials(username)) {
        printf("ERROR! Username invalid.\n");
        return;
    }

    JSON_Value *json_value = json_value_init_object();
    JSON_Object *json_object = json_value_get_object(json_value);
    json_object_set_string(json_object, "username", username);
    json_object_set_string(json_object, "password", password);
    char *payload = json_serialize_to_string(json_value);

    char *message = calloc(BUFLEN, sizeof(char));
    char line[LINELEN];

    sprintf(message, "POST /api/v1/tema/admin/users HTTP/1.1\r\n");

    sprintf(line, "Host: %s\r\n", HOST);
    strcat(message, line);

    sprintf(line, "Content-Type: application/json\r\n");
    strcat(message, line);
    sprintf(line, "Content-Length: %ld\r\n", strlen(payload));
    strcat(message, line);

    sprintf(line, "Cookie: %s\r\n", cookies[cookies_count - 1]);
    strcat(message, line);

    strcat(message, "\r\n");
    strcat(message, payload);

    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);

    char *code = parseResponse(response);
    if (strncmp(code, "200", 3) == 0 || strncmp(code, "201", 3) == 0) {
        printf("SUCCESS: Utilizator adăugat cu succes\n");
    } else {
        printf("ERROR: Nu s-a putut adăuga utilizatorul\n");
    }

    free(code);
    json_value_free(json_value);
    free(payload);
    free(message);
    free(response);
}

void get_users(int sockfd, char* command, char** cookies, int cookies_count) {
    char *message;
    char *response;

    message = compute_get_request(HOST, "/api/v1/tema/admin/users",
                                  NULL, cookies, cookies_count,
                                  NULL, 0, 1);

    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);

    if (strncmp(parseResponse(response), "200", 3) == 0) {
        printf("SUCCESS: Lista utilizatorilor\n");

        char* json_body = strstr(response, "\r\n\r\n") + 4;
        JSON_Value *val = json_parse_string(json_body);
        JSON_Object *obj = json_value_get_object(val);
        JSON_Array *users = json_object_get_array(obj, "users");

        for (int i = 0; i < json_array_get_count(users); i++) {
            JSON_Object *user = json_array_get_object(users, i);
            int id = (int)json_object_get_number(user, "id");
            const char *username = json_object_get_string(user, "username");
            const char *password = json_object_get_string(user, "password");

            printf("#%d %s:%s\n", id, username, password);
        }

        json_value_free(val);
    } else {
        printf("ERROR: Nu ai permisiuni să vezi utilizatorii\n");
    }

    free(message);
    free(response);
}

char* login_user(int sockfd) {
    char *message;
    char *response;

    char admin_username[MAXLEN];
    char username[MAXLEN];
    char password[MAXLEN];

    printf("admin_username=");
    fgets(admin_username, MAXLEN, stdin);
    admin_username[strcspn(admin_username, "\n")] = '\0';

    printf("username=");
    fgets(username, MAXLEN, stdin);
    username[strcspn(username, "\n")] = '\0';

    printf("password=");
    fgets(password, MAXLEN, stdin);
    password[strcspn(password, "\n")] = '\0';

    if (!check_credentials(username)) {
        printf("ERROR: Username invalid.\n");
        return NULL;
    }

    JSON_Value *val = json_value_init_object();
    JSON_Object *obj = json_value_get_object(val);
    json_object_set_string(obj, "admin_username", admin_username);
    json_object_set_string(obj, "username", username);
    json_object_set_string(obj, "password", password);
    char *payload = json_serialize_to_string(val);

    message = calloc(BUFLEN, sizeof(char));
    char line[LINELEN];

    sprintf(message, "POST /api/v1/tema/user/login HTTP/1.1\r\n");

    sprintf(line, "Host: %s\r\n", HOST);
    strcat(message, line);

    sprintf(line, "Content-Type: application/json\r\n");
    strcat(message, line);

    sprintf(line, "Content-Length: %ld\r\n", strlen(payload));
    strcat(message, line);

    strcat(message, "\r\n");
    strcat(message, payload);

    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);

    char *code = parseResponse(response);

    if (strncmp(code, "200", 3) == 0) {
        printf("SUCCESS: Autentificare reușită\n");
    } else {
        printf("ERROR: Username sau parolă incorectă\n");
        free(payload); free(message); free(response); free(code);
        return NULL;
    }

    char *cookie = get_cookie(response);

    json_value_free(val);
    free(payload);
    free(message);
    free(response);
    free(code);

    return cookie;
}

void logout_user(int sockfd, char* command, char** cookies, int cookies_count) {
    char *message;
    char *response;

    message = compute_get_request(HOST, "/api/v1/tema/user/logout",
                                  NULL, cookies, cookies_count,
                                  NULL, 0, 1);

    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);

    char *code = parseResponse(response);

    if (strncmp(code, "200", 3) == 0) {
        printf("SUCCESS: Utilizator delogat\n");
    } else {
        printf("ERROR: Nu ești logat\n");
    }

    free(message);
    free(response);
    free(code);
}

char* get_access(int sockfd, char* command, char** cookies, int cookies_count) {
    char *message;
    char *response;
    char *jwt = NULL;

    message = compute_get_request(HOST, "/api/v1/tema/library/access",
                                  NULL, cookies, cookies_count,
                                  NULL, 0, 1);

    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);

    char *code = parseResponse(response);

    if (strncmp(code, "200", 3) != 0) {
        printf("ERROR: Nu ești logat\n");
        jwt = strdup("incorrect_login");
    } else {
        printf("SUCCESS: Token JWT primit\n");
        jwt = get_token(response);
    }

    free(message);
    free(response);
    free(code);

    return jwt;
}

void get_movies(int sockfd, char* command, char** cookies, int cookies_count, char* jwt) {
    char *message;
    char *response;

    message = compute_get_request(HOST, "/api/v1/tema/library/movies",
                                  NULL, cookies, cookies_count,
                                  jwt, 1, 0);

    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);

    char *code = parseResponse(response);

    if (strncmp(code, "200", 3) != 0) {
        printf("ERROR: Fără acces library\n");
        free(message); free(response); free(code);
        return;
    }

    printf("SUCCESS: Lista filmelor\n");

    char* body = strstr(response, "\r\n\r\n") + 4;
    JSON_Value *val = json_parse_string(body);
    JSON_Object *root = json_value_get_object(val);
    JSON_Array *movies = json_object_get_array(root, "movies");

    for (int i = 0; i < json_array_get_count(movies); i++) {
        JSON_Object *movie = json_array_get_object(movies, i);
        int id = (int)json_object_get_number(movie, "id");
        const char *title = json_object_get_string(movie, "title");
        printf("#%d %s\n", id, title);
    }

    json_value_free(val);
    free(message);
    free(response);
    free(code);
}

void add_movie(int sockfd, char* command, char** cookies, int cookies_count, char* jwt) {
    char *message;
    char *response;

    char title[MAXLEN];
    char year[MAXLEN];
    char description[MAXLEN];
    char rating[MAXLEN];

    printf("title=");
    fgets(title, MAXLEN, stdin);
    title[strcspn(title, "\n")] = '\0';

    printf("year=");
    fgets(year, MAXLEN, stdin);
    year[strcspn(year, "\n")] = '\0';

    printf("description=");
    fgets(description, MAXLEN, stdin);
    description[strcspn(description, "\n")] = '\0';

    printf("rating=");
    fgets(rating, MAXLEN, stdin);
    rating[strcspn(rating, "\n")] = '\0';

    if (!check_number(year) || atof(rating) < 0 || atof(rating) > 10) {
        printf("ERROR: Date invalide\n");
        return;
    }

    JSON_Value *val = json_value_init_object();
    JSON_Object *obj = json_value_get_object(val);

    json_object_set_string(obj, "title", title);
    json_object_set_number(obj, "year", atoi(year));
    json_object_set_string(obj, "description", description);
    json_object_set_number(obj, "rating", atof(rating));

    char *payload = json_serialize_to_string(val);

    message = calloc(BUFLEN, sizeof(char));
    char line[LINELEN];

    sprintf(message, "POST /api/v1/tema/library/movies HTTP/1.1\r\n");

    sprintf(line, "Host: %s\r\n", HOST);
    strcat(message, line);

    sprintf(line, "Content-Type: application/json\r\n");
    strcat(message, line);

    sprintf(line, "Authorization: Bearer %s\r\n", jwt);
    strcat(message, line);

    sprintf(line, "Content-Length: %ld\r\n", strlen(payload));
    strcat(message, line);

    strcat(message, "\r\n");
    strcat(message, payload);

    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);

    char *code = parseResponse(response);

    if (strncmp(code, "200", 3) == 0 || strncmp(code, "201", 3) == 0) {
        printf("SUCCESS: Film adăugat\n");
    } else {
        printf("ERROR: Nu s-a putut adăuga filmul\n");
    }

    free(payload);
    free(message);
    free(response);
    free(code);
    json_value_free(val);
}

void get_movie(int sockfd, char* command, char** cookies, int cookies_count, char* jwt) {
    char *message;
    char *response;

    char id[MAXLEN];

    printf("id=");
    fgets(id, MAXLEN, stdin);
    id[strcspn(id, "\n")] = '\0';

    if (!check_number(id)) {
        printf("ERROR: ID invalid\n");
        return;
    }

    char url[MAXLEN];
    sprintf(url, "/api/v1/tema/library/movies/%s", id);

    message = compute_get_request(HOST, url, NULL,
                                  cookies, cookies_count,
                                  jwt, 1, 0);

    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);

    char *code = parseResponse(response);

    if (strncmp(code, "200", 3) != 0) {
        printf("ERROR: Filmul cu id=%s nu există sau nu ai acces\n", id);
        free(message); free(response); free(code);
        return;
    }

    printf("SUCCESS: Detalii film\n");
    char* body = strstr(response, "\r\n\r\n") + 4;
    JSON_Value *val = json_parse_string(body);
    JSON_Object *obj = json_value_get_object(val);

    const char *title = json_object_get_string(obj, "title");
    int year = (int)json_object_get_number(obj, "year");
    const char *desc = json_object_get_string(obj, "description");
    const char *rating_str = json_object_get_string(obj, "rating");
    double rating = rating_str ? atof(rating_str) : 0.0;

    printf("title: %s\n", title);
    printf("year: %d\n", year);
    printf("description: %s\n", desc);
    printf("rating: %.1f\n", rating);

    json_value_free(val);
    free(message);
    free(response);
    free(code);
}

void update_movie(int sockfd, char* command, char** cookies, int cookies_count, char* jwt) {
    char *response;

    char id[MAXLEN];
    char title[MAXLEN];
    char year[MAXLEN];
    char description[MAXLEN];
    char rating[MAXLEN];

    printf("id=");
    if (fgets(id, MAXLEN, stdin) == NULL) return;
    id[strcspn(id, "\n")] = '\0';

    if (!check_number(id)) {
        printf("ERROR: ID invalid\n");
        return;
    }

    printf("title=");
    fgets(title, MAXLEN, stdin);
    title[strcspn(title, "\n")] = '\0';

    printf("year=");
    fgets(year, MAXLEN, stdin);
    year[strcspn(year, "\n")] = '\0';

    printf("description=");
    fgets(description, MAXLEN, stdin);
    description[strcspn(description, "\n")] = '\0';

    printf("rating=");
    fgets(rating, MAXLEN, stdin);
    rating[strcspn(rating, "\n")] = '\0';

    if (!check_number(year) || atof(rating) < 0 || atof(rating) > 10) {
        printf("ERROR: Date invalide\n");
        return;
    }

    JSON_Value *val = json_value_init_object();
    JSON_Object *obj = json_value_get_object(val);
    json_object_set_string(obj, "title", title);
    json_object_set_number(obj, "year", atoi(year));
    json_object_set_string(obj, "description", description);
    json_object_set_number(obj, "rating", atof(rating));
    char *payload = json_serialize_to_string(val);

    char url[MAXLEN];
    snprintf(url, MAXLEN, "/api/v1/tema/library/movies/%s", id);

    char *message = calloc(BUFLEN, sizeof(char));
    char line[LINELEN];

    sprintf(message, "PUT %s HTTP/1.1\r\n", url);

    sprintf(line, "Host: %s\r\n", HOST);
    strcat(message, line);

    sprintf(line, "Content-Type: application/json\r\n");
    strcat(message, line);

    sprintf(line, "Authorization: Bearer %s\r\n", jwt);
    strcat(message, line);

    sprintf(line, "Content-Length: %ld\r\n", strlen(payload));
    strcat(message, line);

    strcat(message, "\r\n");
    strcat(message, payload);

    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);

    char *code = parseResponse(response);

    if (strncmp(code, "200", 3) == 0) {
        printf("SUCCESS: Film actualizat\n");
    } else {
        printf("ERROR: Nu s-a putut actualiza filmul\n");
    }

    free(code);
    free(payload);
    free(message);
    free(response);
    json_value_free(val);
}

void delete_movie(int sockfd, char* command, char** cookies, int cookies_count, char* jwt) {
    char *message;
    char *response;
    char id[MAXLEN];

    printf("id=");
    if (fgets(id, MAXLEN, stdin) == NULL) return;
    id[strcspn(id, "\n")] = '\0';

    if (!check_number(id)) {
        printf("ERROR: ID invalid\n");
        return;
    }

    char url[MAXLEN];
    snprintf(url, MAXLEN, "/api/v1/tema/library/movies/%s", id);

    message = compute_delete_request(HOST, url, NULL, cookies, cookies_count, jwt);

    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);

    char *code = parseResponse(response);

    if (strncmp(code, "200", 3) == 0) {
        printf("SUCCESS: Film șters cu succes\n");
    } else {
        printf("ERROR: Nu s-a putut șterge filmul\n");
    }

    free(code);
    free(message);
    free(response);
}

void get_collections(int sockfd, char* command, char** cookies, int cookies_count, char* jwt) {
    char *message, *response;

    message = compute_get_request(HOST, "/api/v1/tema/library/collections",
                                  NULL, cookies, cookies_count, jwt, 1, 0);

    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);

    char *code = parseResponse(response);
    if (strncmp(code, "200", 3) != 0) {
        printf("ERROR: Nu ai acces la colecții\n");
        free(message); free(response); free(code);
        return;
    }

    printf("SUCCESS: Lista colecțiilor\n");

    char *body = strstr(response, "\r\n\r\n") + 4;
    JSON_Value *val = json_parse_string(body);
    JSON_Object *root = json_value_get_object(val);

    JSON_Array *collections = json_object_get_array(root, "collections");

    for (int i = 0; i < json_array_get_count(collections); i++) {
        JSON_Object *coll = json_array_get_object(collections, i);
        int id = (int)json_object_get_number(coll, "id");
        const char *title = json_object_get_string(coll, "title");
        printf("#%d: %s\n", id, title);
    }

    json_value_free(val);
    free(code);
    free(message);
    free(response);
}

void add_movie_to_collection(int sockfd, char* command, char** cookies, int cookies_count, char* jwt) {
    char *message, *response;

    char collection_id[MAXLEN], movie_id[MAXLEN];
    printf("collection_id=");
    if (fgets(collection_id, MAXLEN, stdin) == NULL) return;
    collection_id[strcspn(collection_id, "\n")] = '\0';

    printf("movie_id=");
    if (fgets(movie_id, MAXLEN, stdin) == NULL) return;
    movie_id[strcspn(movie_id, "\n")] = '\0';

    if (!check_number(collection_id) || !check_number(movie_id)) {
        printf("ERROR: ID-uri invalide\n");
        return;
    }

    char url[MAXLEN];
    snprintf(url, MAXLEN, "/api/v1/tema/library/collections/%s/movies", collection_id);

    char body_data[LINELEN];
    snprintf(body_data, LINELEN, "{\"id\":%s}", movie_id);
    char *body[] = { body_data };

    message = compute_post_request(HOST, url, "application/json",
                                   body, 1, jwt, 1);

    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);

    if (response == NULL) {
        printf("ERROR: Nu s-a primit răspuns de la server\n");
        free(message);
        return;
    }

    char *code = parseResponse(response);
    if (code == NULL) {
        printf("ERROR: codul HTTP nu a putut fi extras\n");
        printf("RĂSPUNS:\n%s\n", response);
        free(message); free(response);
        return;
    }

    if (strncmp(code, "200", 3) == 0 || strncmp(code, "201", 3) == 0) {
        printf("SUCCESS: Film adăugat în colecție\n");
    } else {
        printf("ERROR: Nu s-a putut adăuga filmul în colecție\n");
    }

    free(code);
    free(message);
    free(response);
}

void add_collection(int sockfd, char* command, char** cookies, int cookies_count, char* jwt) {
    char *message, *response;
    char title[MAXLEN];
    char num_movies_str[MAXLEN];
    int num_movies;

    printf("title=");
    if (fgets(title, MAXLEN, stdin) == NULL) return;
    title[strcspn(title, "\n")] = '\0';

    printf("num_movies=");
    if (fgets(num_movies_str, MAXLEN, stdin) == NULL) return;
    num_movies_str[strcspn(num_movies_str, "\n")] = '\0';
    num_movies = atoi(num_movies_str);

    if (num_movies < 0) {
        printf("ERROR: num_movies invalid\n");
        return;
    }

    char body_data[BUFLEN];
    snprintf(body_data, BUFLEN, "{\"title\":\"%s\"}", title);
    char *body[] = { body_data };

    message = compute_post_request(HOST, "/api/v1/tema/library/collections",
                                   "application/json", body, 1, jwt, 1);

    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);

    if (response == NULL) {
        printf("ERROR: response NULL\n");
        free(message);
        return;
    }

    char *code = parseResponse(response);
    if (code == NULL || (strncmp(code, "200", 3) != 0 && strncmp(code, "201", 3) != 0)) {
        printf("ERROR: Nu s-a putut adăuga colecția\n");
        free(message); free(response); free(code);
        return;
    }

    char *body_start = strstr(response, "\r\n\r\n");
    if (body_start == NULL) {
        printf("ERROR: Body lipsă în răspuns\n");
        free(message); free(response); free(code);
        return;
    }

    body_start += 4;
    JSON_Value *val = json_parse_string(body_start);
    JSON_Object *obj = json_value_get_object(val);
    int collection_id = (int)json_object_get_number(obj, "id");

    printf("SUCCESS: Colecție adăugată cu ID-ul %d\n", collection_id);

    for (int i = 0; i < num_movies; i++) {
        char movie_id[MAXLEN];
        printf("movie_id[%d]=", i);
        if (fgets(movie_id, MAXLEN, stdin) == NULL) return;
        movie_id[strcspn(movie_id, "\n")] = '\0';

        char backup_command[MAXLEN];
        snprintf(backup_command, MAXLEN, "add_movie_to_collection");

        char url[MAXLEN];
        snprintf(url, MAXLEN, "/api/v1/tema/library/collections/%d/movies", collection_id);
        char movie_body[BUFLEN];
        snprintf(movie_body, BUFLEN, "{\"id\":%s}", movie_id);
        char *body_movie[] = { movie_body };

        char *msg = compute_post_request(HOST, url, "application/json",
                                         body_movie, 1, jwt, 1);
        send_to_server(sockfd, msg);
        char *resp = receive_from_server(sockfd);
        char *code2 = parseResponse(resp);

        if (code2 != NULL && (strncmp(code2, "200", 3) == 0 || strncmp(code2, "201", 3) == 0)) {
            printf("SUCCESS: Film %s adăugat în colecție\n", movie_id);
        } else {
            printf("ERROR: Nu s-a putut adăuga filmul %s în colecție\n", movie_id);
        }

        free(msg);
        free(resp);
        free(code2);
    }

    free(message);
    free(response);
    free(code);
    json_value_free(val);
}

void get_collection(int sockfd, char* command, char** cookies, int cookies_count, char* jwt) {
    char *message, *response;
    char id[MAXLEN];

    printf("id=");
    if (fgets(id, MAXLEN, stdin) == NULL) return;
    id[strcspn(id, "\n")] = '\0';

    if (!check_number(id)) {
        printf("ERROR: ID invalid\n");
        return;
    }

    char url[MAXLEN];
    snprintf(url, MAXLEN, "/api/v1/tema/library/collections/%s", id);

    message = compute_get_request(HOST, url, NULL, cookies, cookies_count, jwt, 1, 0);
    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);

    char *code = parseResponse(response);
    if (strncmp(code, "200", 3) != 0) {
        printf("ERROR: Colecția nu există sau nu ai acces\n");
        free(message); free(response); free(code);
        return;
    }

    printf("SUCCESS: Detalii colecție\n");

    char *body = strstr(response, "\r\n\r\n") + 4;
    JSON_Value *val = json_parse_string(body);
    JSON_Object *root = json_value_get_object(val);

    const char *title = json_object_get_string(root, "title");
    const char *owner = json_object_get_string(root, "owner");

    printf("title: %s\n", title);
    printf("owner: %s\n", owner);

    JSON_Array *movies = json_object_get_array(root, "movies");

    for (int i = 0; i < json_array_get_count(movies); i++) {
        JSON_Object *movie = json_array_get_object(movies, i);
        int movie_id = (int)json_object_get_number(movie, "id");
        const char *movie_title = json_object_get_string(movie, "title");
        printf("#%d: %s\n", movie_id, movie_title);
    }

    json_value_free(val);
    free(message);
    free(response);
    free(code);
}

void delete_movie_from_collection(int sockfd, char* command, char** cookies, int cookies_count, char* jwt) {
    char *message, *response;
    char collection_id[MAXLEN], movie_id[MAXLEN];

    printf("collection_id=");
    if (fgets(collection_id, MAXLEN, stdin) == NULL) return;
    collection_id[strcspn(collection_id, "\n")] = '\0';

    printf("movie_id=");
    if (fgets(movie_id, MAXLEN, stdin) == NULL) return;
    movie_id[strcspn(movie_id, "\n")] = '\0';

    if (!check_number(collection_id) || !check_number(movie_id)) {
        printf("ERROR: ID-uri invalide\n");
        return;
    }

    char url[MAXLEN];
    snprintf(url, MAXLEN, "/api/v1/tema/library/collections/%s/movies/%s", collection_id, movie_id);

    message = compute_delete_request(HOST, url, NULL, cookies, cookies_count, jwt);

    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);

    char *code = parseResponse(response);
    if (code && strncmp(code, "200", 3) == 0) {
        printf("SUCCESS: Film șters din colecție\n");
    } else {
        printf("ERROR: Nu s-a putut șterge filmul din colecție\n");
    }

    free(code);
    free(message);
    free(response);
}

void delete_collection(int sockfd, char* command, char** cookies, int cookies_count, char* jwt) {
    char *message, *response;
    char id[MAXLEN];
    printf("id=");
    if (fgets(id, MAXLEN, stdin) == NULL) return;
    id[strcspn(id, "\n")] = '\0';

    if (!check_number(id)) {
        printf("ERROR: ID invalid\n");
        return;
    }

    char url[MAXLEN];
    snprintf(url, MAXLEN, "/api/v1/tema/library/collections/%s", id);

    message = compute_get_request(HOST, url, NULL, cookies, cookies_count, jwt, 1, 0);
    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);
    char *code = parseResponse(response);

    if (code == NULL || strncmp(code, "200", 3) != 0) {
        printf("ERROR: Colecția nu poate fi accesată\n");
        free(code); free(message); free(response);
        return;
    }

    char *body = strstr(response, "\r\n\r\n") + 4;
    JSON_Value *val = json_parse_string(body);
    JSON_Object *root = json_value_get_object(val);
    JSON_Array *movies = json_object_get_array(root, "movies");

    size_t count = json_array_get_count(movies);
    for (size_t i = 0; i < count; i++) {
        JSON_Object *movie = json_array_get_object(movies, i);
        int movie_id = (int)json_object_get_number(movie, "id");

        char del_url[MAXLEN];
        snprintf(del_url, MAXLEN, "/api/v1/tema/library/collections/%s/movies/%d", id, movie_id);
        char *del_msg = compute_delete_request(HOST, del_url, NULL, cookies, cookies_count, jwt);

        send_to_server(sockfd, del_msg);
        char *del_resp = receive_from_server(sockfd);
        char *del_code = parseResponse(del_resp);

        if (del_code && strncmp(del_code, "200", 3) == 0) {
            printf("SUCCESS: Film %d șters din colecție\n", movie_id);
        } else {
            printf("ERROR: Filmul %d NU a putut fi șters\n", movie_id);
        }

        free(del_msg);
        free(del_resp);
        free(del_code);
    }

    snprintf(url, MAXLEN, "/api/v1/tema/library/collections/%s", id);
    char *del_coll_msg = compute_delete_request(HOST, url, NULL, cookies, cookies_count, jwt);
    send_to_server(sockfd, del_coll_msg);
    char *del_coll_resp = receive_from_server(sockfd);
    char *del_coll_code = parseResponse(del_coll_resp);

    if (del_coll_code && strncmp(del_coll_code, "200", 3) == 0) {
        printf("SUCCESS: Colecție ștearsă cu succes\n");
    } else {
        printf("ERROR: Nu s-a putut șterge colecția\n");
    }

    free(del_coll_msg);
    free(del_coll_resp);
    free(del_coll_code);
    free(message);
    free(response);
    free(code);
    json_value_free(val);
}

void delete_user(int sockfd, char* command, char** cookies, int cookies_count) {
    char *message, *response;
    char username[MAXLEN];

    printf("username=");
    if (fgets(username, MAXLEN, stdin) == NULL) return;
    username[strcspn(username, "\n")] = '\0';

    if (strlen(username) == 0) {
        printf("ERROR: Username invalid\n");
        return;
    }

    char url[MAXLEN];
    snprintf(url, MAXLEN, "/api/v1/tema/admin/users/%s", username);

    message = compute_delete_request(HOST, url, NULL, cookies, cookies_count, NULL);

    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);

    if (response == NULL) {
        printf("ERROR: Nu s-a primit răspuns de la server\n");
        free(message);
        return;
    }

    char *code = parseResponse(response);
    if (code == NULL) {
        printf("ERROR: Nu s-a putut obține codul HTTP\n");
        printf("Răspuns:\n%s\n", response);
        free(response); free(message);
        return;
    }

    if (strncmp(code, "200", 3) == 0) {
        printf("SUCCESS: Utilizator șters\n");
    } else {
        printf("ERROR: Nu s-a putut șterge utilizatorul\n");
    }

    free(code);
    free(message);
    free(response);
}

void logout_admin(int sockfd, char* command, char** cookies, int cookies_count) {
    char *message;
    char *response;

    message = compute_get_request(HOST, "/api/v1/tema/admin/logout", NULL, cookies, cookies_count, NULL, 0, 1);
    
    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);

    if (strncmp(parseResponse(response), "200", 3) != 0) {
        printf("ERROR! Nu s-a putut deloga adminul.\n");
    } else {
        printf("SUCCESS! Admin delogat.\n");
    }

    free(message);
    free(response);
}
