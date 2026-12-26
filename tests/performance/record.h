#pragma once

#include <array>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <string>

namespace perf
{

using Clock              = std::chrono::steady_clock;
constexpr int warmup     = 5;
constexpr int batches    = 7;
constexpr int iterations = 20;

struct Batch
{
    std::int64_t                         elapsedNs = 0;
    std::int64_t                         wallNs    = 0;
    std::array<std::int64_t, iterations> frameNs{};
};

using Samples = std::array<Batch, batches>;

struct Display
{
    std::string mode, refreshHz, scale, pixels;
};

std::string runId();
bool        save(const std::filesystem::path& path, const std::string& operation, const std::string& size,
           const Samples& samples, const Display& display);
bool        writeRecord(
           const std::string& operation, const std::string& size, const Samples& samples, const Display& display = {});

} // namespace perf
