//
// Created by shepe on 28.11.2026.
//

#ifndef HEAPS_ERRORS_H
#define HEAPS_ERRORS_H

#define STATUS_OK (E_message) {OK, ""}

typedef enum Errors {
    OK = 0,
    Memory_Error,
    Different_Comparator_Error,
} Errors;

typedef struct Error_message {
    Errors status;
    char* message;
} E_message;

Errors print_error(E_message message);

#endif //HEAPS_ERRORS_H
