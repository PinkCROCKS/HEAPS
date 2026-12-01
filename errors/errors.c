#include "errors.h"

#include <stdio.h>

Errors print_error(E_message message) {
    switch(message.status) {
        case Memory_Error:
            printf("%s\n", message.message);
            return Memory_Error;
        case Different_Comparator_Error:
            printf("%s\n", message.message);
            return Different_Comparator_Error;
        default:
            return OK;
    }
}
