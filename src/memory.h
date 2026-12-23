// Peak RAM used by this program, in MB.
#pragma once
#ifdef _WIN32
#define NOMINMAX
#define PSAPI_VERSION 2
#include <windows.h>
#include <psapi.h>
inline double peakMB() {
    PROCESS_MEMORY_COUNTERS info;
    if (!GetProcessMemoryInfo(GetCurrentProcess(), &info, sizeof(info))) return 0;
    return info.PeakWorkingSetSize / 1048576.0;
}
#else
#include <sys/resource.h>
inline double peakMB() {
    rusage info{};
    getrusage(RUSAGE_SELF, &info);
#ifdef __APPLE__
    return info.ru_maxrss / 1048576.0;        // macOS reports bytes
#else
    return info.ru_maxrss / 1024.0;           // Linux reports KB
#endif
}
#endif
