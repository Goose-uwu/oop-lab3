#pragma once

#include <string>
using std::string;

struct Colors {
    // Цвет текста
    string red   = "\033[31m";
    string blue  = "\033[96m";
    string green = "\033[32m";

    // Цвет фона
    string bg_red    = "\033[41m";
    string bg_yellow = "\033[43m";
    string bg_cyan   = "\033[46m";

    // Сброс цветов
    string text_reset = "\033[39m";
    string reset = "\033[0m";
};