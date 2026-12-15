#include "dbmi.h"

#include <filesystem>

int db_isdir(char *path)
{
    std::error_code error;
    return std::filesystem::is_directory(path, error) ? DB_OK : DB_FAILED;
}
