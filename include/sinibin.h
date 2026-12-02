#ifndef __SINIBIN_H_
#define __SINIBIN_H_

#include <fstream>
#include <string>
#include <vector>

extern std::ifstream sinibin_file;
extern std::vector<char> sinibin_file_array;
extern size_t sinibin_file_size;
extern std::string sinibin_export;

extern bool sinibin_open(std::string path);
extern void sinibin_write_bin(std::string var_name);
extern void sinibin_write_str(std::string var_name);
extern void sinibin_write(std::string var_name, std::string export_path);
extern void sinibin_close();

#endif
