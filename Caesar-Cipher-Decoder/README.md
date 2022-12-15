# Caesar Cipher Decoder

## Overview
A C-based cryptographic utility that decodes Caesar ciphers using dynamic, user-generated shift keys. Instead of relying on a hardcoded offset, the program generates a custom shift metric by applying a bitwise XOR reduction algorithm to a user-provided passphrase. 

## Architecture & Features
* **Dynamic Shift Generation:** Utilizes a sequential XOR checksum over the input key string to compute a normalized decryption offset (1-25).
* **In-Place Decryption:** Modifies the ciphertext buffer in-place to optimize memory usage, utilizing modulo arithmetic to handle circular alphabet boundaries.
* **Robust File I/O:** Safely reads target ciphertext from local file resources, handling dynamic memory allocation and stripping trailing formatting characters to prevent offset corruption.

## Build & Execute
Compile the decoder using standard GCC:

```bash
gcc -Wall -m32 -o decode decode.c
```

Ensure a `cipher.txt` file is in the same directory, then run the executable. You will be prompted to enter a login key to generate the decryption shift:
```bash
./decode
```