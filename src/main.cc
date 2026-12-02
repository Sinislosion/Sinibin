#include "sinibin.h"
#include <cstring>
#include <iostream>
#include <string>

int main(int argc, char** argv) {

    bool plaintext = false;

    if (argc < 4) {
        std::cout << "USAGE: name var_name export_path <plaintext>"
                  << std::endl;
        return 1;
    }

    if (argc == 5) {
        if (strcmp(argv[4], "plaintext") != 0) {
            std::cout << "USAGE: name var_name export_path <plaintext>"
                      << std::endl;
            return 2;
        }
        plaintext = true;
    }

    sinibin_open(argv[1]);

    if (plaintext) {
        sinibin_write_str(argv[2]);
    } else {
        sinibin_write_bin(argv[2]);
    }

    sinibin_export += "\nconst size_t ";
    sinibin_export += argv[2];
    sinibin_export += "_Size = ";
    sinibin_export += std::to_string(sinibin_file_size);
    sinibin_export += ";";

    sinibin_write(argv[2], argv[3]);

    sinibin_close();

    return 0;
}
