#include <curl/curl.h>
#include <stdio.h>
#include "engine.h"

int check_user_exists(const char *hostname, const char *username) {
    CURL *curl;
    CURLcode res;
    long response_code = 0;
    char url[512];

    // Build the modern HTTPS URL
    snprintf(url, sizeof(url), "https://%s/%s", hostname, username);

    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // Just check headers (fast!)
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L); // Follow 301/302 redirects
        curl_easy_setopt(curl, CURLOPT_USERAGENT, "GhostTrace/1.0");
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5L);

        res = curl_easy_perform(curl);

        if (res == CURLE_OK) {
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        }

        curl_easy_cleanup(curl);
    }

    // Modern web: 200 means FOUND
    return (response_code == 200);
}