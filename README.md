# Mini Cipher

A small Windows console tool written in C that encrypts and decrypts any file with a user-supplied key using a repeating-key XOR cipher.

## Features

- Native Windows file dialogs (Win32 `GetOpenFileName` / `GetSaveFileName`) for choosing the input file and save location
- Works on any file type, byte by byte in binary mode
- The same operation encrypts and decrypts: encrypted files get a `.lock` extension, and decrypting removes it and restores the original extension
- Key validation: letters, digits, dot and international characters are accepted

## How it works

Each byte of the input file is XORed with the next character of the key, cycling through the key:

```
output[i] = input[i] ^ key[i % keyLength]
```

Because `(a ^ k) ^ k = a`, running the tool again on a `.lock` file with the same key returns the original file.

## Build

MSVC (Developer Command Prompt):

```
cl main.c /Fe:AutoCipher.exe comdlg32.lib
```

MinGW:

```
gcc main.c -o AutoCipher.exe -lcomdlg32
```

## Usage

1. Run `AutoCipher.exe` and press Enter to pick a file.
2. Press Enter again and choose where to save the result. The suggested name adds `.lock` when encrypting and removes it when decrypting.
3. Enter the key.

## Note

This is a learning project about file I/O, the Win32 API and bitwise operations. A repeating-key XOR cipher is not secure encryption and should not be used to protect sensitive data.
