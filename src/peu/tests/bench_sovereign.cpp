#include <iostream>
#include <chrono>
#include <vector>
#include <thread>
#include <atomic>
#include <numeric>
#include <algorithm>
#include <iomanip>
#include <cstring>
#include <mutex>

#include "burners/token.hpp"
#include "burners/fuel_flow.hpp"
#include "burners/gate_stats.hpp"
#include "../bench/bench_results.hpp"
#include "../bench/bench_profiler.hpp"
#include "../bench/bench_charts.hpp"

using Clock = std::chrono::high_resolution_clock;
using NS    = std::chrono::nanoseconds;
using MS    = std::chrono::milliseconds;

static inline int64_t now_ms() {
    return std::chrono::duration_cast<MS>(Clock::now().time_since_epoch()).count();
}
static inline int64_t now_ns() {
    return std::chrono::duration_cast<NS>(Clock::now().time_since_epoch()).count();
}

BenchResult calc_stats(const std::string& name,
                       std::vector<double>& lat_us,
                       double total_ms,
                       int threads = 1)
{
    std::sort(lat_us.begin(), lat_us.end());
    size_t n = lat_us.size();

    BenchResult r;
    r.bench_name         = name;
    r.ops                = n;
    r.total_time_ms      = total_ms;
    r.throughput_ops_sec = (n / total_ms) * 1000.0;
    r.latency_min_us     = lat_us.front();
    r.latency_max_us     = lat_us.back();
    r.latency_p50_us     = lat_us[size_t(n * 0.50)];
    r.latency_p95_us     = lat_us[size_t(n * 0.95)];
    r.latency_p99_us     = lat_us[size_t(n * 0.99)];
    r.threads            = threads;
    return r;
}

void print_result(const BenchResult& r) {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n  ┌─ " << r.bench_name << "\n";
    std::cout << "  │  Ops          : " << r.ops << "\n";
    std::cout << "  │  Throughput   : " << std::setw(12) << r.throughput_ops_sec  << " ops/sec\n";
    std::cout << "  │  Total time   : " << std::setw(12) << r.total_time_ms       << " ms\n";
    std::cout << "  │  Latency min  : " << std::setw(12) << r.latency_min_us      << " µs\n";
    std::cout << "  │  Latency p50  : " << std::setw(12) << r.latency_p50_us      << " µs\n";
    std::cout << "  │  Latency p95  : " << std::setw(12) << r.latency_p95_us      << " µs\n";
    std::cout << "  │  Latency p99  : " << std::setw(12) << r.latency_p99_us      << " µs\n";
    std::cout << "  └─ Latency max  : " << std::setw(12) << r.latency_max_us      << " µs\n";
}

void print_header(const std::string& title) {
    std::cout << "\n╔══════════════════════════════════════════════════╗\n";
    std::cout << "║  " << std::left << std::setw(48) << title << "║\n";
    std::cout << "╚══════════════════════════════════════════════════╝\n";
}

static const uint8_t SECRET[]  = "sovereign_bench_secret_key_x32!!";
static const size_t  SECRET_LEN = sizeof(SECRET) - 1;
static const int     BENCH_OPS  = 100'000;

void bench_token_mint_undisputed() {
    print_header("BENCH 1 — Undisputed Token Minting (HMAC)");

    mesh::TokenEngine engine(SECRET, SECRET_LEN);
    std::vector<double> lat;
    lat.reserve(BENCH_OPS);

    uint8_t seed[32];
    for (int i = 0; i < 32; ++i) seed[i] = i;

    auto t0 = Clock::now();
    for (int i = 0; i < BENCH_OPS; ++i) {
        PROFILE_SCOPE("undisputed_mint");
        auto s = now_ns();
        engine.mint_undisputed(seed, sizeof(seed), now_ms());
        lat.push_back((now_ns() - s) / 1000.0);
    }
    double ms = std::chrono::duration_cast<MS>(Clock::now() - t0).count();

    auto r = calc_stats("Undisputed Mint", lat, ms);
    print_result(r);
    BenchResultSaver::save(r);
}

void bench_token_mint_flex() {
    print_header("BENCH 2 — Flex Token Minting (Room-to-Room)");

    mesh::TokenEngine engine(SECRET, SECRET_LEN);
    std::vector<double> lat;
    lat.reserve(BENCH_OPS);

    auto t0 = Clock::now();
    for (int i = 0; i < BENCH_OPS; ++i) {
        PROFILE_SCOPE("flex_mint");
        uint8_t src = i % 6, tgt = (i + 1) % 6;
        auto s = now_ns();
        engine.mint_flex(src, tgt, now_ms());
        lat.push_back((now_ns() - s) / 1000.0);
    }
    double ms = std::chrono::duration_cast<MS>(Clock::now() - t0).count();

    auto r = calc_stats("Flex Mint", lat, ms);
    print_result(r);
    BenchResultSaver::save(r);
}

void bench_token_verify() {
    print_header("BENCH 3 — Flex Token Verification");

    mesh::TokenEngine engine(SECRET, SECRET_LEN);
    std::vector<mesh::FlexToken> tokens(BENCH_OPS);
    for (int i = 0; i < BENCH_OPS; ++i) {
        uint8_t src = i % 6, tgt = (i + 1) % 6;
        tokens[i] = engine.mint_flex(src, tgt, now_ms());
    }

    std::vector<double> lat;
    lat.reserve(BENCH_OPS);

    auto t0 = Clock::now();
    for (int i = 0; i < BENCH_OPS; ++i) {
        PROFILE_SCOPE("flex_verify");
        auto s = now_ns();
        engine.verify_flex(tokens[i], now_ms());
        lat.push_back((now_ns() - s) / 1000.0);
    }
    double ms = std::chrono::duration_cast<MS>(Clock::now() - t0).count();

    auto r = calc_stats("Flex Verify", lat, ms);
    print_result(r);
    BenchResultSaver::save(r);
}

void bench_fuel_spend() {
    print_header("BENCH 4 — FuelFlow Spend Operations");

    mesh::FuelFlow fuel;
    std::vector<double> lat;
    lat.reserve(BENCH_OPS);

    auto t0 = Clock::now();
    for (int i = 0; i < BENCH_OPS; ++i) {
        PROFILE_SCOPE("fuel_spend");
        auto s = now_ns();
        fuel.spend(i % 6, 1);
        lat.push_back((now_ns() - s) / 1000.0);
    }
    double ms = std::chrono::duration_cast<MS>(Clock::now() - t0).count();

    auto r = calc_stats("Fuel Spend", lat, ms);
    print_result(r);
    BenchResultSaver::save(r);
}

void bench_gate_stats() {
    print_header("BENCH 5 — GateStats Hit/Miss Recording");

    mesh::GateStats stats;
    std::vector<double> hit_lat, miss_lat;
    hit_lat.reserve(BENCH_OPS / 2);
    miss_lat.reserve(BENCH_OPS / 2);

    BenchProfiler::reset(); // Clear previous profiles

    auto t0 = Clock::now();
    for (int i = 0; i < BENCH_OPS; ++i) {
        auto s = now_ns();
        if (i % 2 == 0) {
            PROFILE_SCOPE("stats_hit");
            stats.record_hit(i % 6, now_ms());
            hit_lat.push_back((now_ns() - s) / 1000.0);
        } else {
            PROFILE_SCOPE("stats_miss");
            stats.record_miss(i % 6, now_ms());
            miss_lat.push_back((now_ns() - s) / 1000.0);
        }
    }
    double ms = std::chrono::duration_cast<MS>(Clock::now() - t0).count();

    std::vector<double> combined = hit_lat;
    combined.insert(combined.end(), miss_lat.begin(), miss_lat.end());

    auto r = calc_stats("Stats Record", combined, ms);
    print_result(r);
    BenchResultSaver::save(r);

    // Show profiler breakdown for this hotspot
    BenchProfiler::report();
}

void bench_concurrent_flex() {
    print_header("BENCH 6 — Concurrent Flex Token Minting");

    const int THREADS  = std::thread::hardware_concurrency();
    const int OPS_EACH = BENCH_OPS / THREADS;

    mesh::TokenEngine engine(SECRET, SECRET_LEN);
    std::atomic<uint64_t> total_ops{0};
    std::vector<std::thread> workers;
    std::vector<double> all_lat;
    std::mutex lat_mutex;

    std::cout << "  Threads: " << THREADS << " × " << OPS_EACH << " ops\n";

    auto t0 = Clock::now();
    for (int t = 0; t < THREADS; ++t) {
        workers.emplace_back([&, t]() {
            std::vector<double> local_lat;
            local_lat.reserve(OPS_EACH);
            for (int i = 0; i < OPS_EACH; ++i) {
                uint8_t src = (t + i) % 6, tgt = (t + i + 1) % 6;
                auto s = now_ns();
                engine.mint_flex(src, tgt, now_ms());
                local_lat.push_back((now_ns() - s) / 1000.0);
            }
            total_ops.fetch_add(OPS_EACH);
            std::lock_guard<std::mutex> lock(lat_mutex);
            all_lat.insert(all_lat.end(), local_lat.begin(), local_lat.end());
        });
    }
    for (auto& w : workers) w.join();
    double ms = std::chrono::duration_cast<MS>(Clock::now() - t0).count();

    auto r = calc_stats("Concurrent Flex", all_lat, ms, THREADS);
    print_result(r);
    std::cout << "  └─ Total ops: " << total_ops.load() << "\n";
    BenchResultSaver::save(r);
}

void bench_concurrent_fuel() {
    print_header("BENCH 7 — Concurrent Fuel Operations");

    const int THREADS  = std::thread::hardware_concurrency();
    const int OPS_EACH = BENCH_OPS / THREADS;

    mesh::FuelFlow fuel;
    std::atomic<uint64_t> total_ops{0};
    std::vector<std::thread> workers;

    std::cout << "  Threads: " << THREADS << " × " << OPS_EACH << " ops\n";

    auto t0 = Clock::now();
    for (int t = 0; t < THREADS; ++t) {
        workers.emplace_back([&, t]() {
            for (int i = 0; i < OPS_EACH; ++i)
                fuel.spend((t + i) % 6, 1);
            total_ops.fetch_add(OPS_EACH);
        });
    }
    for (auto& w : workers) w.join();
    double ms    = std::chrono::duration_cast<MS>(Clock::now() - t0).count();
    double tput  = (total_ops.load() / ms) * 1000.0;

    std::cout << "  │  Total ops    : " << total_ops.load() << "\n";
    std::cout << "  │  Throughput   : " << std::fixed << std::setprecision(2)
              << tput << " ops/sec\n";
    std::cout << "  └─ Total time   : " << ms << " ms\n";

    BenchResult r;
    r.bench_name         = "Concurrent Fuel Ops";
    r.ops                = total_ops.load();
    r.throughput_ops_sec = tput;
    r.total_time_ms      = ms;
    r.latency_min_us     = 0.0;
    r.latency_p50_us     = 0.0;
    r.latency_p95_us     = 0.0;
    r.latency_p99_us     = 0.0;
    r.latency_max_us     = 0.0;
    r.threads            = THREADS;
    BenchResultSaver::save(r);
}

void print_summary() {
    std::cout << "\n╔══════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║              SOVEREIGN PEU — BENCHMARK COMPLETE                 ║\n";
    std::cout << "╚══════════════════════════════════════════════════════════════════╝\n\n";
}

int main(int argc, char** argv) {
    bool ci_mode = false;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--ci") == 0) {
            ci_mode = true;
        }
    }

    std::cout << "\n";
    std::cout << "███████╗ ██████╗ ██╗   ██╗███████╗██████╗ ███████╗██╗ ██████╗ ███╗  ██╗\n";
    std::cout << "██╔════╝██╔═══██╗██║   ██║██╔════╝██╔══██╗██╔════╝██║██╔════╝ ████╗ ██║\n";
    std::cout << "███████╗██║   ██║██║   ██║█████╗  ██████╔╝█████╗  ██║██║  ███╗██╔██╗██║\n";
    std::cout << "╚════██║██║   ██║╚██╗ ██╔╝██╔══╝  ██╔══██╗██╔══╝  ██║██║   ██║██║╚████║\n";
    std::cout << "███████║╚██████╔╝ ╚████╔╝ ███████╗██║  ██║███████╗██║╚██████╔╝██║ ╚███║\n";
    std::cout << "╚══════╝ ╚═════╝   ╚═══╝  ╚══════╝╚═╝  ╚═╝╚══════╝╚═╝ ╚═════╝ ╚═╝  ╚═╝\n";
    std::cout << "                    P E U  —  B E N C H M A R K  S U I T E\n\n";
    std::cout << "  CPU Threads : " << std::thread::hardware_concurrency() << "\n";
    std::cout << "  Ops/bench   : " << BENCH_OPS << "\n";
    if (ci_mode) {
        std::cout << "  Mode        : CI (regression detection enabled)\n";
    }

    bench_token_mint_undisputed();
    bench_token_mint_flex();
    bench_token_verify();
    bench_fuel_spend();
    bench_gate_stats();
    bench_concurrent_flex();
    bench_concurrent_fuel();

    print_summary();

    // Comparison and exports
    BenchResultSaver::print_comparison();
    BenchResultSaver::export_csv();
    BenchResultSaver::export_html();
    
    // Generate charts
    BenchCharts::generate_throughput_chart();
    BenchCharts::generate_latency_chart();
    BenchCharts::generate_regression_heatmap();

    BenchResultSaver::print_history(10);

    std::cout << "✓ All benchmarks complete\n\n";

    // CI mode: exit with failure if regressions detected
    if (ci_mode) {
        bool passed = BenchResultSaver::check_regressions(-5.0, 10.0);
        if (!passed) {
            std::cerr << "\n[CI FAIL] Performance regressions detected!\n";
            return 1;
        }
        std::cout << "[CI PASS] No performance regressions detected.\n";
    }

    return 0;
}
