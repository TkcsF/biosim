#include "Utils.h"
#include <sstream>
#include <iomanip>

#if defined(_MSC_VER)
#include <intrin.h>
#endif

std::string zeroPadInt(int value, int width) {
    std::ostringstream ss;
    ss << std::setw(width) << std::setfill('0') << value;
    return ss.str();
}

uint32_t popcount32(uint32_t x) {
#if defined(__GNUC__) || defined(__clang__) 
    return __builtin_popcount(x);
#elif defined(_MSC_VER)
    return __popcnt(x);
#else
    uint32_t c = 0;
    while (x) {
        x &= (x - 1);
        c++;
    }
    return c;
#endif
}
