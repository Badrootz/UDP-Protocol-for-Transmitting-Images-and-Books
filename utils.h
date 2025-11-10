#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <stdbool.h> 
#include "helpers.h"
#include "requests.h"
#include <stdbool.h>

#define HOST "63.32.125.183"
#define PORT 8081
#define CONTENTTYPE "application/json"
#define MAXLEN 2000

char* login_admin(int sockfd);

void add_user(int sockfd, char* command, char** cookies, int cookies_count);

void get_users(int sockfd, char* command, char** cookies, int cookies_count);

char* login_user(int sockfd);

void logout_user(int sockfd, char* command, char** cookies, int cookies_count);

void add_movie(int sockfd, char* command, char** cookies, int cookies_count, char* jwt);

char* get_access(int sockfd, char* command, char** cookies, int cookies_count);

void get_movies(int sockfd, char* command, char** cookies, int cookies_count, char* jwt);

void get_movie(int sockfd, char* command, char** cookies, int cookies_count, char* jwt);

void update_movie(int sockfd, char* command, char** cookies, int cookies_count, char* jwt);

void delete_movie(int sockfd, char* command, char** cookies, int cookies_count, char* jwt);

void get_collections(int sockfd, char* command, char** cookies, int cookies_count, char* jwt);

void add_collection(int sockfd, char* command, char** cookies, int cookies_count, char* jwt);

void get_collection(int sockfd, char* command, char** cookies, int cookies_count, char* jwt);

void add_movie_to_collection(int sockfd, char* command, char** cookies, int cookies_count, char* jwt);

void delete_movie_from_collection(int sockfd, char* command, char** cookies, int cookies_count, char* jwt);

void delete_collection(int sockfd, char* command, char** cookies, int cookies_count, char* jwt);

void delete_user(int sockfd, char* command, char** cookies, int cookies_count);

bool check_number(char* string);

bool check_credentials(char* string);

char* get_cookie(char* response);

char* parseResponse(char* response);

void logout_admin(int sockfd, char* command, char** cookies, int cookies_count);

