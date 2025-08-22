# XOR File Encryptor

A simple console utility for file encryption and decryption using XOR operation. Written in C++ using low-level Linux/POSIX system calls.

## Features

- **Simplicity**: Uses only XOR operation for encryption
- **Security**: Key is read from a file, not from command line arguments  
- **Informativeness**: Verbose mode with progress bar
- **Cross-platform**: Works on any UNIX-like system (Linux, macOS)
- **Modern C++**: Uses smart pointers (`unique_ptr`) for automatic memory management

## Building

```bash
g++ -o xor_encrypt main.cpp -std=c++17 -O2
