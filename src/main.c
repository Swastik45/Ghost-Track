#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include "engine.h"
#include "parser.h"
#include "auditor.h"

void* perform_audit(void* args) {
    ThreadArgs* data = (ThreadArgs*)args;
    int status = check_user_exists(data->hostname, data->username);
    
    log_audit_result(data->hostname, status);
    
    if (status) {
        // Green text for FOUND
        printf("\033[1;32m[!] HIT: Account found on %-20s\033[0m\n", data->hostname);
    } else {
        // Red text for MISSING
        printf("\033[1;31m[?] MISSING: %-20s\033[0m\n", data->hostname);
    }
    
    free(data);
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <username>\n", argv[0]);
        return 1;
    }

    char *username = argv[1];
    char targets[MAX_TARGETS][256];
    pthread_t threads[MAX_TARGETS];

    system("mkdir -p logs");
    int total = load_targets("targets.txt", targets);

    printf("--- Ghost-Trace OSINT: Searching for '%s' ---\n", username);

    for (int i = 0; i < total; i++) {
        ThreadArgs* args = malloc(sizeof(ThreadArgs));
        snprintf(args->hostname, 256, "%s", targets[i]);
        snprintf(args->username, 256, "%s", username);
        
        pthread_create(&threads[i], NULL, perform_audit, args);
    }

    for (int i = 0; i < total; i++) {
        pthread_join(threads[i], NULL);
    }

    finalize_audit_report();
    return 0;
}