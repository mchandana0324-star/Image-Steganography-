/*
DESCRIPTION :

This header file defines common user-defined data types and enumerations used throughout the project.
It includes typedef for unsigned int and enums for Status (success/failure) and OperationType (encode/decode/unsupported).
It ensures consistency and avoids multiple inclusion using header guards.
*/
#ifndef TYPES_H //prevent the multiple inclusion
#define TYPES_H

/* User defined types */
typedef unsigned int uint;

/* Status will be used in fn. return type */
typedef enum
{
    e_success,
    e_failure
} Status;

typedef enum
{
    e_encode,
    e_decode,
    e_unsupported
} OperationType;

#endif
