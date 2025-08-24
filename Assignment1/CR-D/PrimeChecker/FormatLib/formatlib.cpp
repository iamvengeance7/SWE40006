// If PCH is enabled in the project, this MUST be first:
#include "pch.h"

#define FORMLIB_EXPORTS
#include "formatlib.h"
#include <cstdio>

extern "C" FORMLIB_API int __cdecl format_result_line(int n, int isPrime, char* out, int outSize)
{
    if (!out || outSize <= 0) return 0;
    const char* verdict = isPrime ? "PRIME \xE2\x9C\x94" : "NOT PRIME \xE2\x9D\x8C"; // ✔ / ✖
    int written = std::snprintf(out, (size_t)outSize, "[PrimeChecker] %d is %s", n, verdict);
    return (written > 0 && written < outSize) ? 1 : 0;
}
