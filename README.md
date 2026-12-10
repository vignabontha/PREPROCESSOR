# C Preprocessor

## Project Description

**C Preprocessor** is a command-line program written in C that performs
basic preprocessing on a C source file. It reads the source file,
expands the supported header file, substitutes simple macros, removes
comments, and writes the processed source code to an output `.i` file.

The project is based on the *Preprocessor* specification, which
describes comment removal, file inclusion, macro substitution, and
generation of an extended source file.

## Features

-   **Comment removal:** Detects and removes single-line (`//`) and
    multi-line (`/* ... */`) comments.
-   **Header inclusion:** Reads the contents of `/usr/include/stdio.h`
    when it encounters `#include <stdio.h>` and writes those contents
    into the output.
-   **Simple macro substitution:** Reads object-like macro definitions
    such as `#define PI 3.14` and replaces occurrences of the macro name
    with its defined value.
-   **Output generation:** Writes the processed source code to the
    output file supplied on the command line.

## Technologies

-   C
-   Standard C file-handling functions (`fopen`, `fgets`, `fputs`,
    `fclose`)
-   String-handling functions from `string.h`
-   Dynamic memory allocation (`realloc`)

## Project Structure

The uploaded implementation is provided as a single C source file. A
typical repository layout could be:

``` text
.
├── preprocessor.c
├── inputfile.c
├── output.i
└── README.md
```

Replace `preprocessor.c` with the actual source filename if it is named
differently in your repository.

## Compilation

Compile the source file with GCC:

``` bash
gcc preprocessor.c -o mypreprocessor
```

## Usage

The current implementation expects **two command-line arguments**: the
input C file and the output file.

``` bash
./mypreprocessor inputfile.c inputfile.i
```

For example:

``` bash
./mypreprocessor sample.c sample.i
```

After execution, the processed source is written to `sample.i`.

> **Important:** The supplied PDF shows a one-input-argument interface
> (`./mypreprocessor inputfile.c`) that automatically creates
> `inputfile.i`. The uploaded code currently uses `argc == 3` and
> expects the output filename as the second argument after the
> executable. The code and PDF therefore differ on this point.

## Processing Flow

1.  Read the input C file line by line.
2.  Search for `#include` directives and process the supported `stdio.h`
    header.
3.  Find `#define` directives and substitute the simple macro name with
    its value.
4.  Remove detected single-line and multi-line comments.
5.  Skip preprocessor directive lines and write the remaining source to
    the output file.

## Current Implementation Notes and Limitations

The README describes the uploaded code, not every feature listed in the
PDF specification. The following differences are present in the supplied
implementation:

-   Only `#include <stdio.h>` is explicitly expanded. Other include
    directives are skipped during output rather than having their header
    contents inserted.
-   Simple object-like macros are handled. Function-like macros such as
    `#define SQUARE(x) ((x)*(x))` are not implemented.
-   The macro substitution routine scans the stored source lines; it
    does not restrict replacement to lines after the macro definition.
-   The implementation uses a fixed-size line buffer and fixed-size
    macro name/value arrays, which can limit the input it safely
    handles.
-   The uploaded code is a single source file. The PDF asks for a
    modular project split across `.c` and `.h` files and a `Makefile`;
    those files were not included in the supplied materials.

## Specification Reference

The supplied PDF sets out the project objective and expected features:

-   Remove single-line and multi-line comments.
-   Expand included header-file contents in place of supported
    `#include` lines.
-   Support simple macros and function-like macros.
-   Build an executable named `mypreprocessor`.
-   Use modular `.c` and `.h` files and a `Makefile`.

Some of these are specification goals rather than features present in
the uploaded code; see **Current Implementation Notes and Limitations**
above.
