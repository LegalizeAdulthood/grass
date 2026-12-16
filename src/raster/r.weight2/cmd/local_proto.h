#pragma once

#include <string>

/* input.cpp */
bool stdin_is_terminal();
int input(char *buf, const char *prompt);
/* main_loop.cpp */
int main_loop(const char *result, int action, std::string &title);
/* parse.cpp */
int parse_weight(char *line);
