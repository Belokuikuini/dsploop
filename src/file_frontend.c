#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "dsp.h"

void print_wrong_argc() {
    fprintf(stderr, 
        "usage : dsploop file\n"
    );
    fflush(stderr);
    exit(1);
}

void file_not_found(char* file) {
    fprintf(stderr,
        "File %s not found. Aborting...\n",
        file
    );
    fflush(stderr);
    exit(2);
}

void file_not_read(char* file, FILE* f) {
    if (feof(f)) {
        fprintf(stderr,
            "File %s could is too short!\n",
            file
        );
        fclose(f);
        exit(2);
    } else if (ferror(f)) {
        fprintf(stderr,
            "File %s could not be read\n",
            file
        );
        fclose(f);
        exit(2);
    }
}

void file_not_written(char* file) {
    fprintf(stderr,
        "File %s could not be written to\n",
        file
    );
    exit(2);
}

int main(int argc, char* argv[]) {
    switch (argc) {
        case 1 : {
            print_wrong_argc();
        }
        case 2 : {
            FILE* f = fopen(argv[1], "r+");
            if (!f) {file_not_found(argv[1]);}
            
            char buf[sizeof(header)];
            size_t bytes_read = fread(&buf, sizeof(header), 1, f) * sizeof(header);
            printf("Read %ld bytes\n", bytes_read);
            if (bytes_read != sizeof(header)) {
                file_not_read(argv[1], f);
            }

            header* h = parse(buf);
            debug(h);

            loop(h);

            pre_write(h);
            if (fseek(f, 0, SEEK_SET) == -1) {
                fprintf(stderr, 
                    "File %s could not be set back to start", argv[1]
                );
                free(h);
                fclose(f);
                exit(2);
            }

            memcpy(buf, h, sizeof(header));
            size_t bytes_written = fwrite(buf, sizeof(header), 1, f) * sizeof(header);
            printf("Written %ld bytes\n", bytes_written);
            if (bytes_written != sizeof(header)) {
                free(h);
                fclose(f);
                file_not_written(argv[1]);
            }

            free(h);
            fclose(f);
            exit(0);
        }
        default : {
            print_wrong_argc();
        }
    }
}