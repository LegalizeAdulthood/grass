#ifndef GRASS_MANAGE_FILE_TRANSFER_H
#define GRASS_MANAGE_FILE_TRANSFER_H

#include <filesystem>
#include <vector>

struct ManageFileTransfer
{
    std::filesystem::path source;
    std::filesystem::path destination;
    std::filesystem::path backup;
    bool saved = false;
    bool installed = false;
};

/* A transfer with no source removes the destination. Keep backups in the
 * scratch directory until all changes have succeeded. */
int transfer_map_files(std::vector<ManageFileTransfer> &files,
                       const std::filesystem::path &scratch);

#endif
