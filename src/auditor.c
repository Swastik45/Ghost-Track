#include <stdio.h>
#include <time.h>
#include <pthread.h> // New include for Mutex
#include "auditor.h"

static int integrity_checksum = 0;
pthread_mutex_t log_lock = PTHREAD_MUTEX_INITIALIZER; // The "Key"

void log_audit_result(const char *target, int status) {
    // LOCK: Other threads must wait here if one is already writing
    pthread_mutex_lock(&log_lock);

    FILE *log = fopen("logs/audit_trail.txt", "a");
    if (log) {
        time_t now = time(NULL);
        char *timestamp = ctime(&now);
        timestamp[24] = '\0';

        fprintf(log, "[%s] TARGET: %-20s | STATUS: %s\n", 
                timestamp, target, status ? "FOUND" : "MISSING");
        
        integrity_checksum += status + (int)target[0]; 
        fclose(log);
    }

    // UNLOCK: Give the key to the next thread in line
    pthread_mutex_unlock(&log_lock);
}

void finalize_audit_report() {
    pthread_mutex_lock(&log_lock);
    FILE *log = fopen("logs/audit_trail.txt", "a");
    if (log) {
        fprintf(log, "--- END OF AUDIT | INTEGRITY_SIGNATURE: %X ---\n\n", integrity_checksum);
        fclose(log);
    }
    pthread_mutex_unlock(&log_lock);
    printf("Audit trail saved and signed in logs/audit_trail.txt\n");
}