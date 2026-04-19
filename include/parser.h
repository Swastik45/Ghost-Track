#ifndef PARSER_H
#define PARSER_H

#define MAX_TARGETS 100

// Function to read hostnames from a file into an array
int load_targets(const char *filename, char targets[MAX_TARGETS][256]);

#endif