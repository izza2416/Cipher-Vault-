<<<<<<< HEAD
# CIPHER VAULT

A console-based C++ DSA project for managing, encrypting, analyzing, and processing messages.

## Files

- `main.cpp` — complete C++ source code.
- `messages.txt` — persistent message storage. The program creates/updates this file in its working directory.

## Compile and run

Open a terminal in this folder and run:

```bash
g++ -std=c++11 main.cpp -o cipher_vault
./cipher_vault
```

On Windows with MinGW:

```bash
g++ -std=c++11 main.cpp -o cipher_vault.exe
cipher_vault.exe
```

## File handling

- Existing messages are loaded automatically when the program starts.
- Messages are saved after adding, updating, deleting, encrypting, decrypting, queued encryption, and undo operations.
- The **Save Messages** option remains available in the Admin menu.
- Messages may contain spaces. Each record is stored as `id|type|message` in `messages.txt`.
- Keep `messages.txt` in the program's working directory. If it is missing, the program starts with an empty vault and creates it when the first save occurs.

## Important note

The project persists messages only. Runtime structures such as history, queues, stacks, graph relationships, and the BST index are rebuilt or start empty when the program restarts. Graph edges and history are not currently stored in the file.
=======
# Cipher-Vault
CIPHER VAULT is an interactive cryptanalysis and compression system that analyzes encrypted messages, helps users decrypt them, and applies Huffman coding for efficient data compression.
>>>>>>> 6366207188db8713268044df46a9a280ac0cfb8a
