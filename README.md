# Image Steganography Using C

## Project Overview

Image Steganography is a command-line application developed using C programming that hides secret 
information inside a BMP image without significantly affecting its visual appearance. 
The project uses the Least Significant Bit (LSB) technique to encode secret data into image pixels 
and decode the hidden information when required.

## Features

- Encode secret text files into BMP images.
- Decode hidden information from stego images.
- Least Significant Bit (LSB) encoding and decoding.
- Image capacity verification before encoding.
- Binary file handling and manipulation.
- Command-line argument processing.
- Error handling and input validation.

## Technologies Used

- C Programming
- Bitwise Operators
- File Handling
- Structures and Pointers
- Binary File Processing
- Command-Line Arguments
- LSB Steganography

## Working Principle

### Encoding

1. Read the source BMP image and secret file.
2. Verify the available image capacity.
3. Preserve the BMP header.
4. Embed secret information into the least significant bits of image bytes.
5. Generate the output stego image.

### Decoding

1. Open the encoded stego image.
2. Extract the least significant bits.
3. Reconstruct the hidden information.
4. Store the extracted information in an output file.

## Compilation

```bash
gcc *.c -o stego
```

## Execution

### Encoding

```bash
./stego -e beautiful.bmp secret.txt stego.bmp
```

### Decoding

```bash
./stego -d stego.bmp decoded.txt
```

## Key Challenges and Learnings

- Understanding BMP image structure and binary file processing.
- Implementing LSB encoding and decoding using bitwise operators.
- Handling image capacity and maintaining data integrity.
- Improved knowledge of modular programming, pointers, debugging and file handling.

## Applications

- Hidden information transfer
- Digital watermarking
- Data hiding
- Multimedia security

## Conclusion

This project demonstrates the practical implementation of image steganography using C programming and provides hands-on experience in low-level data manipulation, binary file processing and bitwise operations.
