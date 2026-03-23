# BMP Image Processing in C – HEIG-VD Labs

## Overview

This repository contains a small image processing project written in C, developed as part of laboratory work at **HEIG-VD**.

The project focuses on manipulating **BMP images** and implementing several simple processing tools from scratch using the C language.

## Learning goals

This project was designed to practice:
- file manipulation in binary mode,
- image format handling,
- dynamic memory allocation,
- modular programming in C,
- pixel-level image processing,
- basic filtering and comparison algorithms.

## Project files

- `bmp.h`
  Header file containing the BMP structures and function prototypes.

- `bmp.c`
  Core utility functions to load, save, free, and manipulate BMP images.

- `gray.c`
  Converts a BMP image to grayscale.

- `pepper.c`
  Applies a median filter to reduce salt-and-pepper noise.

- `compare.c`
  Compares two BMP images and generates an output image highlighting differences in red.

## Features

The project currently includes:
- loading BMP images,
- saving BMP images,
- grayscale conversion,
- image comparison,
- median filtering for noise reduction.

## Compilation

A `Makefile` is provided.

Build all executables
```bash
make
```

This will generate the following executables:
 - gray
 - pepper
 - compare

To clean compiled files:

```bash
make clean
```

To re-compile the project:

```bash
make re
```

### Usages

Convert an image to grayscale
```bash
./gray input.bmp output.bmp
```

Apply a median filter
```bash
./pepper input.bmp output.bmp
```

Compare two images
```bash
./compare input.bmp reference.bmp output.bmp
```
