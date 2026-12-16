#pragma once

#include <string>

/* ask_for.cpp */
bool welcome_mat();
bool ask_for_reply(const char *prompt, std::string &answer);
bool ask_for_int(int &number, const char *prompt);
bool ask_for_double(double &number, const char *prompt);
