/*
 *  ctemplate-no-makefile.c 
 *  Program to generate a simple project structure with a main .c file and a matching .h file
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>

#define PROG "// %s\n#include <stdio.h>\n#include <string.h>\n#include <stdlib.h>\n#include <stdint.h>\n#include \"%s.h\"\n\n\nint main(int argc, char** argv)\n{\n    return 0;\n}"
#define HEADER "#ifndef %s_H\n#define %s_H\n\n\n\n#endif // %s_H"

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
