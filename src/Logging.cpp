#include "Logging.h"
#include <fstream>

void logLine(const std::string& path, const std::string& text) {
    std::ofstream f(path, std::ios::app);
    f << text << "\n";
}
