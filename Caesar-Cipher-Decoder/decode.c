/**
 * @file decode.c
 * @brief Caesar cipher decryption utility utilizing dynamic key-shift evaluation.
 * @author Bill Lee
 * @date Fall 2022
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Function Prototypes */
char *read_cipher_file(void); 
char *get_login_key(void);  
char *decode(char *cipher, char *key); 
int  calculate_shifts(char *key);  

int main(int argc, char *argv[]) 
{      
    /* Read encrypted content from local file resource */
    char *cipher = read_cipher_file();
    printf("Your cipher text:\n%s\n", cipher);

    /* Capture user credentials to generate the decryption offset key */
    char *key = get_login_key();

    /* Execute the decryption algorithm in-place */
    char *plaintext = decode(cipher, key);

    /* Output the final plaintext string */
    printf("Plaintext:\n%s\n", plaintext);

    /* Release heap allocations to prevent systemic memory leaks */
    free(cipher);
    free(key);

    return 0;
}     

/**
 * @brief Reads the target ciphertext data stream from the local file system.
 * @return Dynamically allocated buffer containing the normalized ciphertext.
 */
char *read_cipher_file(void) 
{     
    FILE *fp = fopen("cipher.txt", "r");
    if (fp == NULL) {
        fprintf(stderr, "Cannot open file for reading.\n");
        exit(1);
    }

    char *str = malloc(1000);
    if (str == NULL) {
        fprintf(stderr, "Fatal: Memory allocation failed for cipher buffer.\n");
        fclose(fp);
        exit(1);
    }

    /* Extract the primary line of text to processing buffer */
    if (fgets(str, 1000, fp) == NULL) {
        fprintf(stderr, "Error reading cipher text file.\n");
        free(str);
        fclose(fp);
        exit(1);
    }

    /* Safe termination of file streams to prevent descriptor leaks */
    fclose(fp);

    /* Strip trailing newline markers to prevent offset corruptions */
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }

    return str;
}        

/**
 * @brief Manages interactive console polling for the verification key.
 * @return Dynamically allocated buffer holding user credential input.
 */
char *get_login_key(void) 
{    
    char *str = malloc(50);
    if (str == NULL) {
        fprintf(stderr, "Fatal: Memory allocation failed for login key buffer.\n");
        exit(1);
    }

    printf("Your CS login: ");
    if (fgets(str, 50, stdin) == NULL) {
        fprintf(stderr, "Error reading user input.\n");
        free(str);
        exit(1);
    }

    /* Strip trailing newline formatting */
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }

    return str;
}            

/**
 * @brief Decodes the encrypted source via standardized circular right shifts.
 * @param cipher Reference pointer to ciphertext buffer to decode in-place.
 * @param key Reference pointer to input key stream.
 * @return Mutated pointer reference containing the plain text stream.
 */
char *decode(char *cipher, char *key) 
{        
    int shifts = calculate_shifts(key);
    char *p = cipher;

    for (; *p != '\0'; ++p) {
        /* Restrict operations exclusively to lowercase alpha bounds [a-z] */
        if (*p < 'a' || *p > 'z') {
            continue;
        }

        int offset_from_a = *p - 'a';

        /* Compute modulo boundaries for circular alphabet adjustments */
        int new_offset_from_a = (offset_from_a + shifts) % 26;

        /* Re-map index properties to standardized ASCII bytes */
        *p = new_offset_from_a + 'a';
    }

    return cipher; 
}        

/**
 * @brief Computes a bounded shift metric using sequential XOR checksum arithmetic.
 * @param key Reference pointer containing the source hashing key array.
 * @return Normalized shift index ranging between [1-25].
 */
int calculate_shifts(char *key) 
{  
    char *p = key;
    int shifts = 0;

    /* Execute a bitwise XOR reduction loop over the entire string key */
    for (; *p != '\0'; ++p) {
        shifts = shifts ^ *p; 
    }
    
    shifts = abs(shifts % 26);
    
    /* Enforce a baseline change delta if shift evaluation reduces to zero */
    if (shifts == 0) {
        shifts = 1;
    }
    
    return shifts;
}