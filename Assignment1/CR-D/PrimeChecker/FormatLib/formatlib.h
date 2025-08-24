#pragma once
#include "pch.h"
#ifdef FORMLIB_EXPORTS
#  define FORMLIB_API __declspec(dllexport)
#else
#  define FORMLIB_API __declspec(dllimport)
#endif

#ifdef __cplusplus
extern "C" {
#endif

	// Formats a result line into 'out' (ANSI). Returns 1 on success, 0 on error.
	FORMLIB_API int __cdecl format_result_line(int n, int isPrime, char* out, int outSize);

#ifdef __cplusplus
} // extern "C"
#endif
