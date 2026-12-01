#include <fstream>
#include <iostream>
#include <vector>
#include <string>
#include <cstring>

int main(int argc, char** argv) {

    if (argc < 4) {
        std::cout << "USAGE: name var_name export_path <plaintext>" << std::endl;
        return 1;
    }

    if (argc == 5) {
        if (strcmp(argv[4], "plaintext") != 0) {
            std::cout << "USAGE: name var_name export_path <plaintext>" << std::endl;
            return 2;
        }
    }

    std::ifstream f(argv[1], std::ios::binary | std::ios::ate);
    if (!f) {
        std::cerr << "Failed to open file at " << argv[1] << std::endl;
    }
    size_t sz = f.tellg();

    std::string vname = argv[2];
    std::string expPath = argv[3];
    std::string s;
    if (strcmp(argv[4], "plaintext") != 0) {
        s += "#pragma once\n#include <stdlib.h>\n\nconst unsigned char " + vname + "[] = {\n";
    } else {
        s += "#pragma once\n#include <stdlib.h>\n\nconst char " + vname + "[] = {\n";
    }
    std::vector<char> b(sz + 1);

    f.seekg(0, std::ios::beg);
    f.read(b.data(), sz);

    s += "\t";

    for (size_t i = 0; i < sz; i++) {
        if (strcmp(argv[4], "plaintext") != 0) {
            s += std::to_string(static_cast<unsigned char>(b[i]));
        } else {
            s += "'";
            if (b[i] == '\0') {
                s += "\\0";
            } else if (b[i] == '\n') {
                s += "\\n";
            } else {
                s += b[i];
            }
            s += "'";
        }
        if (i != sz - 1) {
            s += ", ";
        }
        if (((i % 8) == 0) && i != 0) {
            s += "\n\t";
        }
    }

    if (strcmp(argv[4], "plaintext") == 0) {
        s += ",'\\0'";
    }

    s += "\n};\n";

    s += "\nconst size_t ";
    s += vname;
    s += "_Size = ";
    s += std::to_string(sz);
    s += ";";

    std::ofstream exp(expPath + "/" + vname + ".h");
    exp << s;
    exp.close();

    return 0;
}
