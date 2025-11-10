#ifndef _REQUESTS_
#define _REQUESTS_

#include "parson.h"

// computes and returns a GET request string (query_params
// and cookies can be set to NULL if not needed)
char *compute_get_request(char *host, char *url, char *query_params,
							char **cookies, int cookies_count, char* jwt, int access_token, int lib);

// computes and returns a POST request string
char *compute_post_request(char *host, char *url, char* content_type, char **body_data,
							int body_data_fields_count, char* jwt, int access_token);

// get the token from the response
char* get_token(char* response);

//	compute and return a DELETE request string
char* compute_delete_request(char *host, char *url, char* queury_params, char** cookies, int cookies_count, char* jwt);

#endif
