# LSB_Image_Steganography
Image Steganography using LSB technique in C

## Project Overview
This project implements Image Steganography using Least Significant Bit(LSB) technique in the C programming language.
The main objective is to hide secret text information inside a BMP image without making noticeable changes to the original 
image. The hidden information can later be retrieved through the decoding process.

## Technologies Used
- C programming
- LSB(Least Significant Bit) Technique
- BMP Image Processing
- GCC Compiler
- Makefile

  ## Project Features
  - Encoding secret text into a BMP image.
  - Decoding hidden text from a stego image.
  - Separate encoding and decoding modules.
  - File handling using C.
  - Supports BMP image files.

  ## Project Structure
 -  ` main.c`    - Main program
 -  ` encode.c`  - Encoding implementation
 -  ` encode.h` - Encoding header file
 -  ` decode.c` - Decoding implementation
 -  ` decode.h` - Decoding header file
 -  ` common.h` - Common definitions
 -  ` types.h` - Data type definitions
 -   `Makefile` - Compilation automation
 -   `beautiful.bmp` - Original input image
 -  `secret.txt` - Secret message input
 -  `stego_img.bmp` - Output stego image
 -  `decoded.txt` - Decoded message output

  ## How It Works
  ### Encoding
  1. Takes BMP image as input.
  2. Reads the secret text file.
  3. Hides the secret message using the LSB technique.
  4. Generates a stego image containing the hidden message.
  ### Decoding
  1. Takes the stego image as input.
  2. Extracts the hidden information using LSB technique.
  3. Saves the extracted message into a text file.

  ## How to Compile and Run
  Compile the project using : make
  Run the generated executable according to the options supported by the program.

  ## Applications
  - Data hiding
  - Information security
  - Digital image steganography
  - Secure communication demonstrations
 
  ## Author
  Divya






