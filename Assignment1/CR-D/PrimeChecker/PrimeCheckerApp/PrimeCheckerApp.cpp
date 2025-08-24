#define NOMINMAX
#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>
#include <direct.h>
#include <cerrno>

// Directory Helper
static bool ensure_dir(const std::string& dir) {
    if (CreateDirectoryA(dir.c_str(), nullptr)) return true;
    DWORD e = GetLastError();
    return (e == ERROR_ALREADY_EXISTS);
}

static std::string choose_log_dir() {
    const std::string primary = "C:\\Logs";
    if (ensure_dir(primary)) return primary;

    char localPath[MAX_PATH] = { 0 };
    DWORD n = GetEnvironmentVariableA("LOCALAPPDATA", localPath, MAX_PATH);
    if (n > 0 && n < MAX_PATH) {
        std::string fallback = std::string(localPath) + "\\PrimeChecker-Logs";
        ensure_dir(fallback);
        return fallback;
    }
    return ".";
}

//Fallback Prime Check
static bool is_prime_internal(int num) {
    if (num <= 1) return false;
    if (num <= 3) return true;
    if (num % 2 == 0 || num % 3 == 0) return false;
    for (int i = 5; i * i <= num; i += 6)
        if (num % i == 0 || num % (i + 2) == 0) return false;
    return true;
}

// NEW: FormatLib loader
typedef int(__cdecl* format_result_line_t)(int, int, char*, int);

static bool try_format_with_formatlib(int n, bool isPrime, std::string& out) {
    HMODULE h = LoadLibraryA("FormatLib.dll");
    if (!h) return false;

    auto fn = reinterpret_cast<format_result_line_t>(GetProcAddress(h, "format_result_line"));
    if (!fn) { FreeLibrary(h); return false; }

    char buf[256] = { 0 };
    bool ok = fn(n, isPrime ? 1 : 0, buf, (int)sizeof(buf)) != 0;
    if (ok) out = buf;

    FreeLibrary(h);
    return ok;
}

// Main
int main() {
    std::cout << "=== Prime Checker App ===\n";
    std::cout << "Enter a number to check if it is prime: ";

    int num;
    std::cin >> num;

    bool isPrime = false;

    // Try load MathLib.dll
    HMODULE h = LoadLibraryA("MathLib.dll");
    if (h) {
        using prime_fn_t = bool(__cdecl*)(int);
        auto fn = reinterpret_cast<prime_fn_t>(GetProcAddress(h, "is_prime"));
        if (fn) {
            isPrime = fn(num);
            std::cout << "(Using MathLib.dll)\n";
        }
        FreeLibrary(h);
    }
    else {
        isPrime = is_prime_internal(num);
        std::cout << "(Using internal checker)\n";
    }

    // Build result line (prefer FormatLib if available)
    std::string result;
    if (!try_format_with_formatlib(num, isPrime, result)) {
        result = isPrime
            ? std::to_string(num) + " is a PRIME number."
            : std::to_string(num) + " is NOT a prime number.";
    }

    std::cout << result << "\n";

    // Save result to log file
    std::string dir = choose_log_dir();
    std::string path = dir + "\\prime_log.txt";
    std::ofstream f(path, std::ios::app);
    if (f) {
        f << result << "\n";
        f.close();
    }

    std::cout << "Result saved to: " << path << "\n";
    std::cout << "Press Enter to exit...";
    std::cin.ignore();
    std::cin.get();
    return 0;
}
