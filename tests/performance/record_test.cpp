#include "record.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>

namespace fs = std::filesystem;

namespace {

void require(bool ok, const char* message)
{
    if (!ok) {
        throw std::runtime_error(message);
    }
}

std::string read(const fs::path& path)
{
    std::ifstream input(path);
    return {std::istreambuf_iterator<char>(input), {}};
}

} // namespace

int main()
{
    const auto root = fs::temp_directory_path() / ("xege-check-" + perf::runId());
    try {
        require(fs::create_directory(root), "cannot create test directory");
        perf::Samples samples{};
        for (auto& batch : samples) {
            batch.elapsedNs = 123;
        }
        const auto path = root / "test.csv";
        require(perf::save(path, "copy", "1080p", samples, {}), "valid record");
        const auto original = read(path);
        require(original.find("peak_bytes") != std::string::npos, "missing peak");
        require(std::count(original.begin(), original.end(), '\n') == 1 + perf::batches, "batch count");
        samples[0].elapsedNs = 456;
        require(!perf::save(path, "copy", "1080p", samples, {}), "overwritten");
        require(read(path) == original, "changed existing file");
        require(!perf::save(path / "bad.csv", "copy", "4k", samples, {}), "write error");
        samples.back().elapsedNs = 0;
        require(!perf::save(root / "bad.csv", "alpha", "4k", samples, {}), "missing batch");
        samples.back().elapsedNs = -1;
        require(!perf::save(root / "bad.csv", "alpha", "4k", samples, {}), "negative time");
        const perf::Display display{"manual,\"test\"", "60", "2", "3840x2160"};
        for (auto& batch : samples) {
            batch.frameNs.fill(10);
            batch.wallNs = 250;
            batch.elapsedNs = 200;
        }
        require(perf::save(root / "window.csv", "window", "1080p", samples, display), "window");
        require(read(root / "window.csv").find("\"manual,\"\"test\"\"\"") != std::string::npos,
                "CSV escaping");
        samples[0].frameNs[0] = 11;
        require(!perf::save(root / "bad.csv", "window", "1080p", samples, display), "frame sum");
        samples[0].frameNs[0] = 10;
        samples[0].wallNs = 199;
        require(!perf::save(root / "bad.csv", "window", "1080p", samples, display), "wall time");
        require(!fs::exists(root / "bad.csv"), "incomplete file published");
        fs::remove_all(root);
        std::cout << "record checks passed\n";
    } catch (const std::exception& e) {
        std::cerr << root << ": " << e.what() << '\n';
        return 1;
    }
}
