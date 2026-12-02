#include "sinibin.h"
#include <fstream>
#include <iostream>

std::ifstream sinibin_file;
std::vector<char> sinibin_file_array;
size_t sinibin_file_size;
std::string sinibin_export;

bool sinibin_open(std::string path) {
    sinibin_file.open(path, std::ios::binary | std::ios::ate);
    if (!sinibin_file) {
        std::cerr << "Failed to open file at " << path << std::endl;
        return false;
    }
    sinibin_file_size = sinibin_file.tellg();

    sinibin_file.seekg(0, std::ios::beg);
    sinibin_file_array.resize(sinibin_file_size);
    sinibin_file.read(sinibin_file_array.data(), sinibin_file_size);

    return true;
}

void sinibin_write_bin(std::string var_name) {
    sinibin_export +=
        "#pragma once\n#include <stdlib.h>\n\nconst unsigned char ";
    sinibin_export += var_name;
    sinibin_export += "[] = {\n\t";

    size_t o = 0;
    for (size_t i = 0; i < sinibin_file_size; i++) {
        sinibin_export +=
            std::to_string(static_cast<unsigned char>(sinibin_file_array[i]));
        if (i != (sinibin_file_size - 1)) {
            sinibin_export += ", ";
        }
        if (o == 7) {
            sinibin_export += "\n\t";
            o = 0;
        }
        o++;
    }

    sinibin_export += "\n};";
}

void sinibin_write_str(std::string var_name) {
    sinibin_export += "#pragma once\n#include <stdlib.h>\n\nconst char* ";
    sinibin_export += var_name;
    sinibin_export += "= \n\t\"";

    for (int i = 0; i < sinibin_file_size; i++) {
        char c = sinibin_file_array[i];

        switch (c) {
            case '\n':
                sinibin_export += "\\n\"\n\t\"";
                break;

            case '\0':
                sinibin_export += "\\0\"";
                break;

            default:
                sinibin_export += sinibin_file_array[i];
                break;
        }
    }

    sinibin_export += "\\0\";";
}

void sinibin_write(std::string var_name, std::string export_path) {
    std::ofstream export_file(export_path + "/" + var_name + ".h");
    export_file << sinibin_export;
    export_file.close();
}

void sinibin_close() {
    sinibin_file.close();
}
