#include <stdio.h>
#include <unistd.h> //open
#include <stdint.h> //uint8_t
#include <string.h> //strncpy
#include <math.h> //sqrt
#include <stdlib.h> //malloc

/* 
------ main.c -------
---------------------
  *See* your files 
   as bmp images ! 
---------------------
*/

//calculate pixels in width and height, aka the rounded square root of the final amount of pixels
#define PIXELS ((uint32_t)widthAndHeight/bpp) //returns a long double btw

//define ANSI codes so i can use color
#define BLK "\x1b[30m"
#define RED "\x1b[31m"
#define GRN "\x1b[32m"
#define YLW "\x1b[33m"
#define BLU "\x1b[34m"
#define CYN "\x1b[36m"
#define CLEAR "\x1b[0m"

int getFileSize(FILE *file){
    fseek(file, 0, SEEK_END);
    int size = ftell(file);
    fseek(file, 0, SEEK_SET);

    return size;
}

int getSquareRootOfFileSize(int size){
    int result = (int)sqrt(size);
    return result;
}

void writeSizeIntoHeader(uint8_t *header, int offset, uint32_t size){
    header[offset + 0] = (size >> 0) & 0xFF; //write at offset but in little-endian
    header[offset + 1] = (size >> 8) & 0xFF;
    header[offset + 2] = (size >> 16) & 0xFF;
    header[offset + 3] = (size >> 24) & 0xFF;
}

int main (int argc, char*argv[]){
    printf("\x1b[H\x1b[J"); //clear screen
    if(argc==1){
        printf(RED "Error: no file selected.\n" CLEAR "Usage : %s yourfile.*\n", argv[0]);
        return -1;
    }

    int bpp = 2; //may change later
    //hardcoded BMP header
    uint8_t header[0x36] = {
        0x42, 0x4D, 0x36, 0x30, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x36, 0x04, 0x00, 0x00, 0x28, 0x00,
        0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x01, 0x00, 0x08, 0x00, 0x00, 0x00, //0xFFFFFF00 will be replaced later with the right sizes
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC4, 0x0E, 0x00, 0x00, 0xC4, 0x0E, 0x00, 0x00, 0x00, 0x01,
        0x00, 0x00, 0x00, 0x01, 0x00, 0x00
    };

    char* inputFileName = argv[1];  //set argument 1 as the input file name
    printf("Opening "CYN "%s" CLEAR "...\n", inputFileName);
    FILE *inputFile = fopen(inputFileName, "rb");

    //append ".bmp" to file name
    char outputFileName[32];
    snprintf(outputFileName, sizeof(outputFileName), "%s.bmp", argv[1]);

    printf("Opening output file as " CYN "%s\n" CLEAR, outputFileName);
    FILE *outputFile = fopen(outputFileName, "wb"); //output file

    //get file size
    printf("Calculating file size...\n");
    int inputFileSize = getFileSize(inputFile);
    printf("File size is " GRN "%d" CLEAR " bytes.\n", inputFileSize);
    int widthAndHeight = getSquareRootOfFileSize(inputFileSize);
    printf("Image is gonna be " YLW "%ld"CLEAR"x"YLW"%ld"CLEAR" pixels in size.\n", PIXELS, PIXELS);

    //prepare header
    printf("Writing size into header...\n");
    writeSizeIntoHeader(header, 0x12, PIXELS);
    writeSizeIntoHeader(header, 0x16, PIXELS);
        
    //write header to final file
    fwrite(header, sizeof(uint8_t), 0x36, outputFile);
    
    //allocate buffer for copying input file
    printf("Allocating buffer for file...\n");
    uint8_t *buffer = malloc(inputFileSize);
    fread(buffer, 1, inputFileSize, inputFile);
    printf("Writing "CYN"%s"CLEAR"...\n", outputFileName);
    fwrite(buffer, 1, inputFileSize, outputFile);
    // fwrite(header, sizeof(uint8_t), 0x36, outputFile);

    printf("Press " YLW "ENTER" CLEAR " to quit...\n");
    getchar(); //wait until ENTER is pressed

    printf("\x1b[H\x1b[J"); //clear screen

    //free and close buffers, obviously
    free(buffer);
    fclose(inputFile);
    fclose(outputFile);
    return 0;
}
