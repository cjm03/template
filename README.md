# template
This program generates a .c file, a .h file, and a Makefile. Both the .c and .h files are created with a name prepended to them.
## contents
If you were to run `./template project`, the .c file will generate with:
```c
// project.c
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include "project.h"

int main(int argc, char** argv)
{
    return 0;
}
```
The .h file:
```c
#ifndef PROJECT_H
#define PROJECT_H



#endif // PROJECT_H
```
And the Makefile:
```make
# Makefile
CC=gcc
CFLAGS=-O2 -Wall -pedantic -std=c99
project:
    $(CC) project.c $(CFLAGS) -o project
clean:
    rm project
```
### compile
Compiling is as straightforward as it gets: `gcc ctemplate.c -o template`.
### usage
Simply run `./template <project name>` to generate a Makefile, <project name>.c, and <project name>.h file. To make this accessible across the system I recommend placing the binary in a location that allows that.
I chose to put `alias template="~/Github/template/template` in my fish configuration file.
