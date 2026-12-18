#ifndef GRASS_SESSION_H
#define GRASS_SESSION_H

#include <filesystem>
#include <string>
#include <vector>

std::filesystem::path session_base();
std::filesystem::path create_session_directory();
void session_setenv(const char *name, const std::string &value);
std::string session_pid();
std::string session_shell();
char session_path_separator();
int session_run(const std::vector<std::string> &arguments, bool interactive);

#endif
