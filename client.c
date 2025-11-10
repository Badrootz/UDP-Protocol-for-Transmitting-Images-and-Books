#include "utils.h"
#include "helpers.h"
#include "requests.h"

int main(int argc, char *argv[]) {
    char command[MAXLEN];
    int sock_fd;

    int logged_in = 0;
    int has_access = 0;

    char** cookies = (char**) calloc(10, sizeof(char*));
    for (int i = 0; i < 10; i++) {
        cookies[i] = (char*) calloc(MAXLEN, sizeof(char));
    }

    int cookies_count = 0;
    char* jwt = (char*) calloc(MAXLEN, sizeof(char));

    while(1) {
        sock_fd = open_connection(HOST, PORT, AF_INET, SOCK_STREAM, 0);
        if (sock_fd < 0) {
            perror("ERROR! opening socket");
            exit(1);
        }

        fgets(command, MAXLEN, stdin);

        if (strncmp(command, "login_admin", 11) == 0) {
    if (logged_in == 1) {
        printf("ERROR! Already logged in.\n");
        continue;
    }

    char* cookie = login_admin(sock_fd);
    if (cookie != NULL && strncmp(cookie, "ERROR!", 6) != 0) {
        cookies[cookies_count++] = cookie;
        logged_in = 1;
    }
}


else if (strncmp(command, "add_user", 8) == 0) {
    if (logged_in == 0) {
        printf("ERROR! Trebuie să fii logat ca admin.\n");
    } else {
        add_user(sock_fd, command, cookies, cookies_count);
    }
}

else if (strncmp(command, "get_users", 9) == 0) {
    if (logged_in == 0) {
        printf("ERROR! Trebuie să fii logat ca admin.\n");
    } else {
        get_users(sock_fd, command, cookies, cookies_count);
    }
}

else if (strncmp(command, "logout_admin", 12) == 0) {
    if (logged_in == 0) {
        printf("ERROR! You must be logged in to logout.\n");
    } else {
        logout_admin(sock_fd, command, cookies, cookies_count);
        logged_in = 0;
        has_access = 0;
    }
}

else if (strncmp(command, "login", 5) == 0) {
    if (logged_in == 1) {
        printf("ERROR! Ești deja logat.\n");
        continue;
    }

    char* cookie = login_user(sock_fd);
    if (cookie != NULL && strncmp(cookie, "ERROR!", 6) != 0) {
        cookies[cookies_count++] = cookie;
        logged_in = 1;
    }
}

else if (strncmp(command, "add_movie_to_collection", 23) == 0) {
    if (logged_in == 0 || has_access == 0) {
        printf("ERROR! Trebuie să fii logat și să ai acces la library.\n");
    } else {
        add_movie_to_collection(sock_fd, command, cookies, &cookies_count, jwt);
    }
}

else if (strncmp(command, "delete_movie_from_collection", 28) == 0) {
    if (logged_in == 0 || has_access == 0) {
        printf("ERROR! Trebuie să fii logat și să ai acces la library.\n");
    } else {
        delete_movie_from_collection(sock_fd, command, cookies, cookies_count, jwt);
    }
}

else if (strncmp(command, "logout", 6) == 0) {
    if (logged_in == 0) {
        printf("ERROR! Nu ești logat.\n");
    } else {
        logout_user(sock_fd, command, cookies, cookies_count);
        logged_in = 0;
        has_access = 0;
    }
}

else if (strncmp(command, "get_access", 10) == 0) {
    if (logged_in == 0) {
        printf("ERROR! Trebuie să fii logat înainte.\n");
    } else {
        jwt = get_access(sock_fd, command, cookies, cookies_count);
        if (jwt != NULL && strcmp(jwt, "incorrect_login") != 0) {
            has_access = 1;
        }
    }
}

else if (strncmp(command, "add_movie", 9) == 0) {
    if (logged_in == 0 || has_access == 0) {
        printf("ERROR! Trebuie să fii logat și să ai acces la library.\n");
    } else {
        add_movie(sock_fd, command, cookies, cookies_count, jwt);
    }
}

else if (strncmp(command, "get_movies", 10) == 0) {
    if (logged_in == 0 || has_access == 0) {
        printf("ERROR! Trebuie să fii logat și să ai acces la library.\n");
    } else {
        get_movies(sock_fd, command, cookies, cookies_count, jwt);
    }
}

else if (strncmp(command, "get_movie", 9) == 0) {
    if (logged_in == 0 || has_access == 0) {
        printf("ERROR! Trebuie să fii logat și să ai acces la library.\n");
    } else {
        get_movie(sock_fd, command, cookies, cookies_count, jwt);
    }
}

else if (strncmp(command, "update_movie", 12) == 0) {
    if (logged_in == 0 || has_access == 0) {
        printf("ERROR! Trebuie să fii logat și să ai acces la library.\n");
    } else {
        update_movie(sock_fd, command, cookies, cookies_count, jwt);
    }
}

else if (strncmp(command, "delete_movie", 12) == 0) {
    if (logged_in == 0 || has_access == 0) {
        printf("ERROR! Trebuie să fii logat și să ai acces la library.\n");
    } else {
        delete_movie(sock_fd, command, cookies, cookies_count, jwt);
    }
}

else if (strncmp(command, "get_collections", 15) == 0) {
    if (logged_in == 0 || has_access == 0) {
        printf("ERROR! Trebuie să fii logat și să ai acces la library.\n");
    } else {
        get_collections(sock_fd, command, cookies, cookies_count, jwt);
    }
}

else if (strncmp(command, "add_collection", 14) == 0) {
    if (logged_in == 0 || has_access == 0) {
        printf("ERROR! Trebuie să fii logat și să ai acces la library.\n");
    } else {
        add_collection(sock_fd, command, cookies, cookies_count, jwt);
    }
}

else if (strncmp(command, "get_collection", 14) == 0) {
    if (logged_in == 0 || has_access == 0) {
        printf("ERROR! Trebuie să fii logat și să ai acces la library.\n");
    } else {
        get_collection(sock_fd, command, cookies, cookies_count, jwt);
    }
}

else if (strncmp(command, "delete_collection", 17) == 0) {
    if (logged_in == 0 || has_access == 0) {
        printf("ERROR! Trebuie să fii logat și să ai acces la library.\n");
    } else {
        delete_collection(sock_fd, command, cookies, cookies_count, jwt);
    }
}

else if (strncmp(command, "delete_user", 11) == 0) {
    if (logged_in == 0) {
        printf("ERROR: Nu ești logat ca admin\n");
    } else {
        delete_user(sock_fd, command, cookies, cookies_count);
    }
}

else if (strncmp(command, "exit", 4) == 0) {
            break;
        }

        close_connection(sock_fd);
    }

    free(jwt);
    for (int i = 0; i < cookies_count; i++) {
        free(cookies[i]);
    }
    free(cookies);

    return 0;
}
