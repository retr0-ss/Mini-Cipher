#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include <commdlg.h> 
#include <ctype.h> 

const char *LOCK_EXTENSION = ".lock";

// --- HELPER: Extract extension from filename ---
void getExtensionFromFilename(char *filename, char *extBuffer) {
    char tempName[MAX_PATH];
    strcpy(tempName, filename);

    int len = strlen(tempName);
    int lockLen = strlen(LOCK_EXTENSION);
    
    // If it has .lock, remove it first
    if (len > lockLen && strcmp(tempName + len - lockLen, LOCK_EXTENSION) == 0) {
        tempName[len - lockLen] = '\0'; 
    }

    // Find the real extension
    char *dot = strrchr(tempName, '.');
    if (dot && dot != tempName) {
        strncpy(extBuffer, dot + 1, 9);
        extBuffer[9] = '\0';
    } else {
        strcpy(extBuffer, "dat"); 
    }
}

// --- WINDOWS OPEN FILE DIALOG ---
int selectFile(char *buffer, int bufferSize) {
    OPENFILENAME ofn;
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFile = buffer;
    ofn.lpstrFile[0] = '\0';
    ofn.nMaxFile = bufferSize;
    ofn.lpstrFilter = "All Files\0*.*\0";
    ofn.nFilterIndex = 1;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;
    return GetOpenFileName(&ofn); 
}

// --- WINDOWS SAVE FILE DIALOG ---
int saveFile(char *buffer, int bufferSize, char *defaultExt) {
    OPENFILENAME ofn;
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFile = buffer; 
    ofn.nMaxFile = bufferSize;
    ofn.lpstrFilter = "All Files\0*.*\0";
    ofn.nFilterIndex = 1;
    ofn.lpstrDefExt = defaultExt; 
    ofn.Flags = OFN_OVERWRITEPROMPT; 
    return GetSaveFileName(&ofn);
}

// --- SMART NAME SUGGESTION ---
void prepareSuggestedName(char *inputName, char *outputBuffer) {
    int len = strlen(inputName);
    int lockLen = strlen(LOCK_EXTENSION);
    strcpy(outputBuffer, inputName);

    if (len > lockLen && strcmp(inputName + len - lockLen, LOCK_EXTENSION) == 0) {
        outputBuffer[len - lockLen] = '\0'; // Decrypt mode suggestion
    } 
    else {
        strcat(outputBuffer, LOCK_EXTENSION); // Encrypt mode suggestion
    }
}

// --- PASSWORD VALIDATION ---
int isValidKey(char *key) {
    for (int i = 0; key[i] != '\0'; i++) {
        // Cast to unsigned char to handle Extended ASCII (Values 128-255)
        unsigned char c = (unsigned char)key[i];

        
        if (!isalnum(c) && c != '.' && c < 128) {
            return 0; 
        }
    }
    return 1; 
}

int main() {
    FILE *inputFile, *outputFile;
    char inputFilename[MAX_PATH] = "";
    char outputFilename[MAX_PATH] = "";
    char detectedExt[10] = ""; 
    char key[100];
    int ch;
    int keyIndex = 0;
    int validPassword = 0; 

    system("color 0B"); // Aqua Color
    printf("==========================================\n");
    printf("      AUTO CIPHER - ENGLISH EDITION       \n");
    printf("==========================================\n\n");

    // 1. SELECT INPUT
    printf("[1/3] Press ENTER to select input file...");
    getchar(); 

    if (selectFile(inputFilename, MAX_PATH)) {
        printf(" -> Selected: %s\n\n", inputFilename);
    } else {
        return 1;
    }

    getExtensionFromFilename(inputFilename, detectedExt);

    // 2. SELECT SAVE LOCATION
    prepareSuggestedName(inputFilename, outputFilename);
    
    printf("[2/3] Press ENTER to choose where to save...");
    getchar();

    if (saveFile(outputFilename, MAX_PATH, detectedExt)) {
        printf(" -> Destination: %s\n\n", outputFilename);
    } else {
        return 1;
    }

    // 3. SECURE PASSWORD INPUT
    do {
        printf("[3/3] Enter Key (Alphanumeric, Dot, or Intl. Characters): ");
        scanf("%99s", key);

        // Clear input buffer (Removes leftover Enter key)
        int c;
        while ((c = getchar()) != '\n' && c != EOF);

        if (isValidKey(key)) {
            validPassword = 1; 
        } else {
            printf("Error: Unsupported character used!\n");
            printf("Allowed: A-Z, 0-9, Dot (.) and International Letters.\n");
            printf("Forbidden: ?, !, *, @, Space, etc.\n\n");
        }

    } while (validPassword == 0);

    int keyLength = strlen(key); 

    // PROCESS FILES
    inputFile = fopen(inputFilename, "rb");
    outputFile = fopen(outputFilename, "wb");

    if (!inputFile || !outputFile) {
        printf("Error: File permission denied or path invalid.\n");
        system("pause");
        return 1;
    }

    printf("\nProcessing... Please wait...\n");

    // XOR ENCRYPTION/DECRYPTION
    while ((ch = fgetc(inputFile)) != EOF) {
        fputc(ch ^ key[keyIndex % keyLength], outputFile);
        keyIndex++;
    }

    printf("\n SUCCESS! File saved successfully.\n");
    printf("==========================================\n");
    
    printf("Press any key to exit...");
    system("pause > nul");

    return 0;
}
