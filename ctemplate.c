/*
 *  ctemplate.c 
 *  Program to generate a simple project structure with a main .c file, a matching .h file, and a Makefile
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>

#define PROG "// %s\n#include <stdio.h>\n#include <string.h>\n#include <stdlib.h>\n#include <stdint.h>\n#include \"%s.h\"\n\n\nint main(int argc, char** argv)\n{\n    return 0;\n}"
#define HEADER "#ifndef %s_H\n#define %s_H\n\n\n\n#endif // %s_H"
#define MAKEFILE "# Makefile\nCC=gcc\nCFLAGS=-O2 -Wall -pedantic -std=c99\n%s:\n\t$(CC) %s.c $(CFLAGS) -o %s\nclean:\n\trm %s\n"

int main(int argc, char** argv)
{
    if (argc < 2) {
        printf("usage: %s <name>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char content[512];
    char* file = malloc(strlen(argv[1]) + 3);
    char* nameupper = malloc(strlen(argv[1]) + 1);

    strcpy(file, argv[1]);
    strcpy(nameupper, argv[1]);

    for (int i = 0; i < strlen(argv[1]); i++) {
        nameupper[i] = toupper(nameupper[i]);
    }

    memset(content, 0, sizeof(content));

    FILE* mk = fopen("Makefile", "w");
    snprintf(content, sizeof(content), MAKEFILE, argv[1], argv[1], argv[1], argv[1]);
    fwrite(content, sizeof(char), strlen(content), mk);
    fclose(mk);

    // Create the .c file
    strcat(file, ".c"); // FILE = <name>.c
    memset(content, 0, sizeof(content));

    FILE* fdc = fopen(file, "w"); 
    snprintf(content, sizeof(content), PROG, file, argv[1]);
    fwrite(content, sizeof(char), strlen(content), fdc);
    fclose(fdc);

    // Create the .h file
    file[strlen(argv[1]) + 1] = 'h'; // FILE = <name>.h
    memset(content, 0, sizeof(content));

    FILE* fdh = fopen(file, "w");
    snprintf(content, sizeof(content), HEADER, nameupper, nameupper, nameupper);
    fwrite(content, sizeof(char), strlen(content), fdh);
    fclose(fdh);

    free(file);
    free(nameupper);
    return 0;
}
