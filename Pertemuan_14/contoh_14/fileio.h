#ifndef FILEIO_H
#define FILEIO_H

#include <string>
#include "mahasiswa.h"

bool muat(Database& db, const std::string& path);
bool simpan(const Database& db, const std::string& path);

#endif
