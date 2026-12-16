#include <system_error>
#include "list.h"
#include "file_transfer.h"

namespace fs = std::filesystem;

int transfer_map_files(std::vector<ManageFileTransfer> &files,
                       const fs::path &scratch)
{
    std::error_code error;
    bool complete = true;
    bool restored = true;
    hold_signals(1);
    for (ManageFileTransfer &file : files)
    {
        if (fs::exists(file.destination, error))
        {
            fs::rename(file.destination, file.backup, error);
            file.saved = !error;
        }
        if (!error && !file.source.empty())
        {
            fs::create_directories(file.destination.parent_path(), error);
            if (!error)
            {
                fs::rename(file.source, file.destination, error);
                file.installed = !error;
            }
        }
        if (error)
        {
            G_warning("Cannot update <%s>: %s", file.destination.string().c_str(),
                      error.message().c_str());
            complete = false;
            break;
        }
    }

    if (!complete)
    {
        for (std::vector<ManageFileTransfer>::reverse_iterator file = files.rbegin();
             file != files.rend(); ++file)
        {
            if (file->installed)
            {
                fs::rename(file->destination, file->source, error);
                if (error)
                {
                    restored = false;
                    continue;
                }
            }
            if (file->saved)
            {
                fs::rename(file->backup, file->destination, error);
                if (error)
                    restored = false;
            }
        }
    }
    if (restored)
        fs::remove_all(scratch, error);
    if (!restored || error)
        G_warning("Cannot clean up staged files in <%s>", scratch.string().c_str());
    hold_signals(0);

    return complete ? 0 : -1;
}
