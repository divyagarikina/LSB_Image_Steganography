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

  ## How to Run
### Prerequisites
- GCC Compiler
- Make utility
- Linux/Ubuntu environment
### Step 1: Compile the Project
Open the terminal in the project directory and execute:
```bash
make
```
This compiles all C source files and generates the executable `out.exe`.
### Step 2: Encoding
To hide a secret text file inside a BMP image:
```bash
./out.exe -e beautiful.bmp secret.txt stego.bmp
```
**Arguments:**
- `-e` : Encoding operation
- `beautiful.bmp` : Original BMP image
- `secret.txt` : Secret text file
- `stego.bmp` : Output encoded BMP image
### Step 3: Decoding
To extract the hidden secret message:
```bash
./out.exe -d stego.bmp decoded.txt
```
**Arguments:**
- `-d` : Decoding operation
- `stego.bmp` : Encoded BMP image
- `decoded.txt` : Output file containing the extracted message
### Step 4: Verify the Output
```bash
cat decoded.txt
```
To verify that both files contain identical data:
```bash
diff secret.txt decoded.txt
```
### Step 5: Clean the Project
To remove the generated object files and executable:
```bash
make clean
```
  ## Applications
  - Data hiding
  - Information security
  - Digital image steganography
  - Secure communication demonstrations
 
  ## Author
  Divya






