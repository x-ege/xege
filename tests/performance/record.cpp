#include "record.h"

#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string_view>

#ifdef _WIN32
#include <windows.h>
#include <psapi.h>
#else
#include <sys/resource.h>
#include <sys/utsname.h>
#include <unistd.h>
#ifdef __APPLE__
#include <sys/sysctl.h>
#endif
#endif

namespace perf
{
namespace fs = std::filesystem;

namespace
{

struct Machine
{
    std::string   name, system, cpu;
    std::uint64_t peakBytes = 0;
};

Machine machineInfo()
{
    Machine m;
#ifdef _WIN32
    char  host[MAX_COMPUTERNAME_LENGTH + 1]{};
    DWORD length = sizeof host;
    if (GetComputerNameA(host, &length)) {
        m.name = host;
    }
    m.system = "Windows";
    char  build[64]{};
    DWORD bytes = sizeof build;
    if (RegGetValueA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", "CurrentBuildNumber",
            RRF_RT_REG_SZ, nullptr, build, &bytes) == ERROR_SUCCESS)
    {
        m.system += std::string(" ") + build;
    }
    if (const char* cpu = std::getenv("PROCESSOR_IDENTIFIER")) {
        m.cpu = cpu;
    }
    PROCESS_MEMORY_COUNTERS counters{};
    if (GetProcessMemoryInfo(GetCurrentProcess(), &counters, sizeof counters)) {
        m.peakBytes = counters.PeakWorkingSetSize;
    }
#else
    struct utsname info{};
    if (uname(&info) == 0) {
        m.name   = info.nodename;
        m.system = std::string(info.sysname) + " " + info.release;
        m.cpu    = info.machine;
    }
    struct rusage usage{};
    if (getrusage(RUSAGE_SELF, &usage) == 0 && usage.ru_maxrss > 0) {
        m.peakBytes = static_cast<std::uint64_t>(usage.ru_maxrss);
#ifdef __linux__
        m.peakBytes *= 1024;
#endif
    }
#ifdef __APPLE__
    char        model[256]{};
    std::size_t length = sizeof model;
    if (sysctlbyname("machdep.cpu.brand_string", model, &length, nullptr, 0) == 0) {
        m.cpu = model;
    }
#else
    std::ifstream cpu("/proc/cpuinfo");
    for (std::string line; std::getline(cpu, line);) {
        if (line.find("model name") == 0 && line.find(": ") != std::string::npos) {
            m.cpu = line.substr(line.find(": ") + 2);
            break;
        }
    }
#endif
#endif
    if (const char* name = std::getenv("EGE_PERF_MACHINE")) {
        m.name = name;
    }
    return m;
}

const char* architecture()
{
#if defined(__aarch64__) || defined(_M_ARM64)
    return "arm64";
#elif defined(__x86_64__) || defined(_M_X64)
    return "x86_64";
#elif defined(__i386__) || defined(_M_IX86)
    return "x86";
#else
    return "unknown";
#endif
}

bool valid(const Batch& batch, bool window)
{
    if (batch.elapsedNs <= 0) {
        return false;
    }
    if (!window) {
        return batch.wallNs == 0;
    }
    auto remaining = batch.elapsedNs;
    for (auto frame : batch.frameNs) {
        if (frame <= 0 || frame > remaining) {
            return false;
        }
        remaining -= frame;
    }
    return remaining == 0 && batch.wallNs >= batch.elapsedNs;
}

} // namespace

std::string runId()
{
    const auto now = std::chrono::system_clock::now().time_since_epoch();
#ifdef _WIN32
    const auto pid = GetCurrentProcessId();
#else
    const auto pid = getpid();
#endif
    return std::to_string(std::chrono::duration_cast<std::chrono::nanoseconds>(now).count()) + "-" +
        std::to_string(pid);
}

bool save(const fs::path& path, const std::string& operation, const std::string& size, const Samples& samples,
    const Display& display)
{
    const auto m      = machineInfo();
    const bool window = operation == "window";
    if (std::string_view(EGE_PERF_CONFIG) != "Release" || m.peakBytes == 0 || m.name.empty() || m.system.empty() ||
        m.cpu.empty() || (window && display.mode.empty()))
    {
        std::cerr << "Release build, machine details and peak memory required\n";
        return false;
    }
    for (const auto& batch : samples) {
        if (!valid(batch, window)) {
            std::cerr << "Invalid batch for " << operation << ' ' << size << '\n';
            return false;
        }
    }

    try {
        fs::create_directories(path.parent_path());
        auto temp  = path;
        temp      += "." + runId() + ".part";
        if (fs::exists(path)) {
            std::cerr << "Run already exists: " << path << '\n';
            return false;
        }
        std::ofstream out;
        out.exceptions(std::ios::badbit | std::ios::failbit);
        out.open(temp);
        out << "run,operation,size,input,machine,system,cpu,arch,backend,compiler,flags,revision,library,"
               "config,warmup,batch,iterations,elapsed_ns,peak_bytes,mode,refresh_hz,scale,pixels,wall_ns,frame_ns\n";
        const char* input = operation == "copy" ? "tile4x3-SRCCOPY" :
            window                              ? "manual-frame-id" :
                                                  "ARGB32-80ff0000-blue-128";
        for (int i = 0; i < batches; ++i) {
            const auto& b = samples[i];
            out << path.stem().string() << ',' << operation << ',' << size << ',' << input << ','
                << std::quoted(m.name, '"', '"') << ',' << std::quoted(m.system, '"', '"') << ','
                << std::quoted(m.cpu, '"', '"') << ',' << architecture() << ',' << EGE_PERF_BACKEND << ','
                << EGE_PERF_COMPILER << ',' << std::quoted(EGE_PERF_FLAGS, '"', '"') << ',' << EGE_PERF_REVISION << ','
                << EGE_PERF_LIBRARY << ',' << EGE_PERF_CONFIG << ',' << warmup << ',' << i + 1 << ',' << iterations
                << ',' << b.elapsedNs << ',' << m.peakBytes;
            if (window) {
                out << ',' << std::quoted(display.mode, '"', '"') << ',' << display.refreshHz << ',' << display.scale
                    << ',' << display.pixels << ',' << b.wallNs << ',';
                for (int j = 0; j < iterations; ++j) {
                    out << (j ? " " : "") << b.frameNs[j];
                }
            } else {
                out << ",,,,,,";
            }
            out << '\n';
        }
        out.close();
        // A hard link publishes the complete file atomically without replacing an earlier run.
        std::error_code publishError;
        fs::create_hard_link(temp, path, publishError);
        fs::remove(temp);
        if (publishError) {
            std::cerr << "Cannot publish " << path << ": " << publishError.message() << '\n';
            return false;
        }
        return true;
    }
    catch (const std::exception& error) {
        std::cerr << "Cannot save " << path << ": " << error.what() << '\n';
        return false;
    }
}

bool writeRecord(const std::string& operation, const std::string& size, const Samples& samples, const Display& display)
{
    const auto path =
        fs::path("performance") / "Release" / ("performance." + operation + "." + size) / (runId() + ".csv");
    if (!save(path, operation, size, samples, display)) {
        return false;
    }
    std::cout << "Saved " << path << '\n';
    return true;
}

} // namespace perf
