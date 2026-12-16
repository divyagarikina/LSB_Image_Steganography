#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "decode.h"
#include "common.h"

OperationType check_operation_type(char *argv[])
{
    if (strcmp(argv[1], "-e") == 0)
    {
        return e_encode;
    }
    else if (strcmp(argv[1], "-d") == 0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}

int main(int argc, char *argv[])
{
    EncodeInfo encInfo;

    // Check minimum arguments
    if (argc < 2)
    {
        printf("ERROR: Insufficient arguments\n");
        return 1;
    }

    // Identify operation
    OperationType op_type = check_operation_type(argv);

    if (op_type == e_encode)
    {
        printf("Encoding selected\n");

        // Validate argument count
        if (argc < 4 || argc > 5)
        {
            printf("ERROR: Invalid number of arguments\n");
            return 1;
        }

        // Validate encoding arguments
        if (read_and_validate_encode_args(argv, &encInfo) == e_failure)
        {
            printf("ERROR: Invalid encoding arguments\n");
            return 1;
        }

        // Start encoding
        if (do_encoding(&encInfo) == e_failure)
        {
            printf("ERROR: Encoding failed\n");
            return 1;
        }
    }
    else if (op_type == e_decode)
    {
        printf("Decoding selected\n");

        // Check the number of command-line arguments
        if (argc < 3 || argc > 4)
        {
            printf("ERROR: Invalid number of arguments\n");
            return 1;
        }
    
        DecodeInfo decInfo;
    
        // Validate the decoding arguments
        if (read_and_validate_decode_args(argv, &decInfo) == e_failure)
        {
            printf("ERROR: Invalid decoding arguments\n");
            return 1;
        }
    
        // Perform decoding
        if (do_decoding(&decInfo) == e_failure)
        {
            printf("ERROR: Decoding failed\n");
            return 1;
        }
    }
    else
    {
        printf("ERROR: Unsupported operation\n");
        return 1;
    }

    return 0;
}