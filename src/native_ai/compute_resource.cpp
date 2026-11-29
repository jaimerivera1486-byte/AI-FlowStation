// Compute Resource Implementation — WP4: Local Inference & Compute
// Hardware capability detection, resource constraints, model compatibility
// Supports Android/Termux, Debian PRoot, and standard Linux environments

#include "native_ai/compute_resource.hpp"
#include <cstdio>
#include <cstring>
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <thread>
#include <chrono>
#include <filesystem>
#include <regex>
#include <unistd.h>
#include <sys/utsname.h>
#include <sys/sysinfo.h>
#include <sys/statvfs.h>

namespace native_ai {

// ═══════════════════════════════════════════════════════════════════════════════
// ComputeResourceManager Implementation
// ═══════════════════════════════════════════════════════════════════════════════

ComputeResourceManager::ComputeResourceManager() 
    : monitoring_active_(false), monitoring_interval_(std::chrono::seconds(1)) {
    // Initialize with default cache directory
    const char* home = std::getenv("HOME");
    if (home) {
        cache_directory_ = std::string(home) + "/.cache/ai-flowstation/models";
    } else {
        cache_directory_ = "/tmp/ai-flowstation/models";
    }
    std::filesystem::create_directories(cache_directory_);
    
    // Initial detection
    detect_system_resources();
}

std::expected<SystemResources, std::string> ComputeResourceManager::detect_system_resources() {
    std::lock_guard<std::mutex> lock(resources_mutex_);
    
    system_resources_ = SystemResources{};
    
    detect_architecture();
    detect_cpu();
    detect_memory();
    detect_devices();
    detect_environment();
    detect_storage();
    
    return system_resources_;
}

const SystemResources& ComputeResourceManager::get_system_resources() const {
    std::lock_guard<std::mutex> lock(resources_mutex_);
    return system_resources_;
}

void ComputeResourceManager::refresh_resources() {
    detect_system_resources();
}

void ComputeResourceManager::detect_architecture() {
    struct utsname uts;
    if (uname(&uts) == 0) {
        system_resources_.kernel_version = uts.release;
        system_resources_.os_name = uts.sysname;
        
        std::string machine = uts.machine;
        if (machine == "x86_64" || machine == "amd64") {
            system_resources_.architecture = Architecture::X86_64;
        } else if (machine == "aarch64" || machine == "arm64") {
            system_resources_.architecture = Architecture::ARM64;
        } else if (machine == "armv7l" || machine == "armv7") {
            system_resources_.architecture = Architecture::ARM32;
        } else if (machine == "riscv64") {
            system_resources_.architecture = Architecture::RISCV64;
        } else {
            system_resources_.architecture = Architecture::UNKNOWN;
        }
    }
    
    // Try to get OS version from /etc/os-release
    std::string os_release = read_file("/etc/os-release");
    if (!os_release.empty()) {
        std::istringstream iss(os_release);
        std::string line;
        while (std::getline(iss, line)) {
            if (line.rfind("VERSION_ID=", 0) == 0) {
                system_resources_.os_version = line.substr(11);
                // Remove quotes
                if (system_resources_.os_version.front() == '"') {
                    system_resources_.os_version = system_resources_.os_version.substr(1, system_resources_.os_version.size() - 2);
                }
                break;
            }
        }
    }
}

void ComputeResourceManager::detect_cpu() {
    // Read /proc/cpuinfo
    std::string cpuinfo = read_file("/proc/cpuinfo");
    if (!cpuinfo.empty()) {
        std::istringstream iss(cpuinfo);
        std::string line;
        uint32_t cores = 0;
        uint32_t threads = 0;
        std::string model;
        
        while (std::getline(iss, line)) {
            if (line.rfind("model name", 0) == 0 && model.empty()) {
                size_t colon = line.find(':');
                if (colon != std::string::npos) {
                    model = line.substr(colon + 1);
                    // Trim whitespace
                    model.erase(0, model.find_first_not_of(" \t"));
                    model.erase(model.find_last_not_of(" \t") + 1);
                }
            } else if (line.rfind("processor", 0) == 0) {
                threads++;
            } else if (line.rfind("cpu cores", 0) == 0) {
                size_t colon = line.find(':');
                if (colon != std::string::npos) {
                    cores = std::stoul(line.substr(colon + 1));
                }
            } else if (line.rfind("cpu MHz", 0) == 0 && system_resources_.cpu_freq_mhz == 0) {
                size_t colon = line.find(':');
                if (colon != std::string::npos) {
                    system_resources_.cpu_freq_mhz = static_cast<uint64_t>(std::stod(line.substr(colon + 1)));
                }
            } else if (line.rfind("Features", 0) == 0 || line.rfind("flags", 0) == 0) {
                size_t colon = line.find(':');
                if (colon != std::string::npos) {
                    std::string features = line.substr(colon + 1);
                    std::istringstream fss(features);
                    std::string feature;
                    while (fss >> feature) {
                        system_resources_.cpu_features.push_back(feature);
                    }
                }
            }
        }
        
        system_resources_.cpu_model = model.empty() ? "Unknown" : model;
        system_resources_.cpu_cores = cores > 0 ? cores : threads;
        system_resources_.cpu_threads = threads;
    }
    
    // Fallback using sysconf
    if (system_resources_.cpu_threads == 0) {
        long nprocs = sysconf(_SC_NPROCESSORS_ONLN);
        if (nprocs > 0) {
            system_resources_.cpu_threads = static_cast<uint32_t>(nprocs);
            system_resources_.cpu_cores = system_resources_.cpu_threads;
        }
    }
}

void ComputeResourceManager::detect_memory() {
    struct sysinfo si;
    if (sysinfo(&si) == 0) {
        system_resources_.total_ram_bytes = static_cast<uint64_t>(si.totalram) * si.mem_unit;
        system_resources_.available_ram_bytes = static_cast<uint64_t>(si.freeram) * si.mem_unit;
        system_resources_.swap_total_bytes = static_cast<uint64_t>(si.totalswap) * si.mem_unit;
        system_resources_.swap_free_bytes = static_cast<uint64_t>(si.freeswap) * si.mem_unit;
    }
    
    // Also read /proc/meminfo for more details
    std::string meminfo = read_file("/proc/meminfo");
    if (!meminfo.empty()) {
        std::istringstream iss(meminfo);
        std::string line;
        while (std::getline(iss, line)) {
            if (line.rfind("MemAvailable:", 0) == 0) {
                system_resources_.available_ram_bytes = parse_meminfo_value(line, "MemAvailable:") * 1024;
            }
        }
    }
}

void ComputeResourceManager::detect_devices() {
    system_resources_.devices.clear();
    
    // CPU as a compute device
    DeviceCapabilities cpu_device;
    cpu_device.type = DeviceType::CPU;
    cpu_device.name = system_resources_.cpu_model;
    cpu_device.vendor = "Generic";
    cpu_device.compute_units = system_resources_.cpu_threads;
    cpu_device.clock_rate_mhz = system_resources_.cpu_freq_mhz;
    cpu_device.supports_fp32 = true;
    
    // Check for SIMD support
    for (const auto& feature : system_resources_.cpu_features) {
        std::string f = feature;
        std::transform(f.begin(), f.end(), f.begin(), ::tolower);
        if (f.find("avx2") != std::string::npos || f.find("avx") != std::string::npos) {
            cpu_device.supports_fp16 = true;
        }
        if (f.find("fma") != std::string::npos) {
            cpu_device.supports_tensor_cores = true; // FMA can accelerate matrix ops
        }
        if (f.find("neon") != std::string::npos) {
            cpu_device.supports_fp16 = true;
            cpu_device.supports_int8 = true;
        }
    }
    
    cpu_device.total_memory_bytes = system_resources_.total_ram_bytes;
    cpu_device.free_memory_bytes = system_resources_.available_ram_bytes;
    system_resources_.devices.push_back(cpu_device);
    
    // Detect GPUs
    DeviceCapabilities nvidia = detect_nvidia_gpu();
    if (nvidia.type != DeviceType::UNKNOWN_DEVICE) {
        system_resources_.devices.push_back(nvidia);
    }
    
    DeviceCapabilities amd = detect_amd_gpu();
    if (amd.type != DeviceType::UNKNOWN_DEVICE) {
        system_resources_.devices.push_back(amd);
    }
    
    DeviceCapabilities intel = detect_intel_gpu();
    if (intel.type != DeviceType::UNKNOWN_DEVICE) {
        system_resources_.devices.push_back(intel);
    }
    
    DeviceCapabilities apple = detect_apple_gpu();
    if (apple.type != DeviceType::UNKNOWN_DEVICE) {
        system_resources_.devices.push_back(apple);
    }
}

DeviceCapabilities ComputeResourceManager::detect_nvidia_gpu() const {
    DeviceCapabilities device;
    device.type = DeviceType::UNKNOWN_DEVICE;
    
    // Try nvidia-smi
    std::string output = read_file("/proc/driver/nvidia/gpus/0/information");
    if (output.empty()) {
        // Try running nvidia-smi
        FILE* pipe = popen("nvidia-smi --query-gpu=name,memory.total,memory.free,driver_version,compute_cap --format=csv,noheader,nounits 2>/dev/null", "r");
        if (pipe) {
            char buffer[1024];
            if (fgets(buffer, sizeof(buffer), pipe)) {
                std::string line(buffer);
                pclose(pipe);
                
                // Parse CSV: name, memory.total, memory.free, driver_version, compute_cap
                std::istringstream iss(line);
                std::string token;
                std::vector<std::string> fields;
                while (std::getline(iss, token, ',')) {
                    // Trim
                    token.erase(0, token.find_first_not_of(" \t"));
                    token.erase(token.find_last_not_of(" \t") + 1);
                    fields.push_back(token);
                }
                
                if (fields.size() >= 5) {
                    device.type = DeviceType::GPU_NVIDIA;
                    device.name = fields[0];
                    device.vendor = "NVIDIA";
                    device.driver_version = fields[3];
                    device.total_memory_bytes = std::stoull(fields[1]) * 1024 * 1024;
                    device.free_memory_bytes = std::stoull(fields[2]) * 1024 * 1024;
                    
                    // Parse compute capability for features
                    float cc = std::stof(fields[4]);
                    if (cc >= 7.0f) device.supports_tensor_cores = true;
                    if (cc >= 5.3f) device.supports_fp16 = true;
                    if (cc >= 6.1f) device.supports_int8 = true;
                    device.supports_fp32 = true;
                }
            }
        }
    }
    
    return device;
}

DeviceCapabilities ComputeResourceManager::detect_amd_gpu() const {
    DeviceCapabilities device;
    device.type = DeviceType::UNKNOWN_DEVICE;
    
    // Check for ROCm
    FILE* pipe = popen("rocm-smi --showproductname --showmeminfo vram --showdriver 2>/dev/null | head -20", "r");
    if (pipe) {
        char buffer[2048];
        std::string output;
        while (fgets(buffer, sizeof(buffer), pipe)) {
            output += buffer;
        }
        pclose(pipe);
        
        if (!output.empty() && output.find("GPU") != std::string::npos) {
            device.type = DeviceType::GPU_AMD;
            device.vendor = "AMD";
            // Parse output for details (simplified)
            device.name = "AMD GPU (ROCm)";
            device.supports_fp32 = true;
            device.supports_fp16 = true;
            device.supports_int8 = true;
        }
    }
    
    return device;
}

DeviceCapabilities ComputeResourceManager::detect_intel_gpu() const {
    DeviceCapabilities device;
    device.type = DeviceType::UNKNOWN_DEVICE;
    
    // Check for Intel GPU (i915, Xe)
    std::string render_nodes = read_file("/sys/class/drm/renderD128/device/uevent");
    if (!render_nodes.empty() && render_nodes.find("VENDOR=0x8086") != std::string::npos) {
        device.type = DeviceType::GPU_INTEL;
        device.vendor = "Intel";
        device.name = "Intel GPU";
        device.supports_fp32 = true;
        device.supports_fp16 = true;
    }
    
    return device;
}

DeviceCapabilities ComputeResourceManager::detect_apple_gpu() const {
    DeviceCapabilities device;
    device.type = DeviceType::UNKNOWN_DEVICE;
    
    // On macOS, check for Metal support
    #ifdef __APPLE__
    device.type = DeviceType::GPU_APPLE;
    device.vendor = "Apple";
    device.name = "Apple GPU (Metal)";
    device.supports_fp32 = true;
    device.supports_fp16 = true;
    #endif
    
    return device;
}

void ComputeResourceManager::detect_environment() {
    // Check for Android
    system_resources_.is_android = std::filesystem::exists("/system/build.prop");
    
    // Check for Termux
    const char* termux = std::getenv("TERMUX_VERSION");
    system_resources_.is_termux = (termux != nullptr);
    
    // Check for PRoot
    const char* proot = std::getenv("PROOT_VERSION");
    system_resources_.is_proot = (proot != nullptr);
    if (!system_resources_.is_proot) {
        // Check if we're in a proot environment
        std::string environ = read_file("/proc/self/environ");
        if (environ.find("PROOT") != std::string::npos) {
            system_resources_.is_proot = true;
        }
    }
    
    // Check for containers
    if (std::filesystem::exists("/.dockerenv")) {
        system_resources_.is_container = true;
        system_resources_.container_runtime = "docker";
    } else if (std::filesystem::exists("/run/.containerenv")) {
        system_resources_.is_container = true;
        system_resources_.container_runtime = "podman";
    }
    
    // Check cgroup for container info
    std::string cgroup = read_file("/proc/1/cgroup");
    if (cgroup.find("docker") != std::string::npos) {
        system_resources_.is_container = true;
        system_resources_.container_runtime = "docker";
    } else if (cgroup.find("podman") != std::string::npos) {
        system_resources_.is_container = true;
        system_resources_.container_runtime = "podman";
    }
}

void ComputeResourceManager::detect_storage() {
    struct statvfs stat;
    if (statvfs(cache_directory_.c_str(), &stat) == 0) {
        system_resources_.disk_free_bytes = static_cast<uint64_t>(stat.f_bavail) * stat.f_frsize;
    }
    
    // Get filesystem type
    std::string mounts = read_file("/proc/mounts");
    std::istringstream iss(mounts);
    std::string line;
    while (std::getline(iss, line)) {
        std::istringstream lss(line);
        std::string device, mount_point, fs_type;
        lss >> device >> mount_point >> fs_type;
        if (mount_point == "/" || mount_point == cache_directory_) {
            system_resources_.disk_fs_type = fs_type;
            break;
        }
    }
}

std::vector<DeviceCapabilities> ComputeResourceManager::list_devices(DeviceType type) const {
    std::lock_guard<std::mutex> lock(resources_mutex_);
    std::vector<DeviceCapabilities> result;
    for (const auto& device : system_resources_.devices) {
        if (type == DeviceType::UNKNOWN_DEVICE || device.type == type) {
            result.push_back(device);
        }
    }
    return result;
}

std::expected<DeviceCapabilities, std::string> ComputeResourceManager::get_device(const std::string& device_name) const {
    std::lock_guard<std::mutex> lock(resources_mutex_);
    for (const auto& device : system_resources_.devices) {
        if (device.name == device_name) {
            return device;
        }
    }
    return std::unexpected("Device not found: " + device_name);
}

std::expected<std::string, std::string> ComputeResourceManager::select_best_device(const ModelRequirements& requirements) const {
    std::lock_guard<std::mutex> lock(resources_mutex_);
    
    std::string best_device;
    int best_score = -1;
    
    for (const auto& device : system_resources_.devices) {
        int score = 0;
        
        // Prefer GPU if model requires it
        if (requirements.requires_gpu) {
            if (device.type >= DeviceType::GPU_NVIDIA && device.type <= DeviceType::GPU_APPLE) {
                score += 100;
            } else {
                score -= 1000; // Strongly prefer GPU for GPU-required models
            }
        }
        
        // Check VRAM
        if (requirements.min_vram_bytes > 0) {
            if (device.free_memory_bytes >= requirements.recommended_vram_bytes) {
                score += 50;
            } else if (device.free_memory_bytes >= requirements.min_vram_bytes) {
                score += 20;
            } else {
                score -= 50;
            }
        }
        
        // Check RAM (for CPU)
        if (device.type == DeviceType::CPU) {
            if (system_resources_.available_ram_bytes >= requirements.recommended_ram_bytes) {
                score += 30;
            } else if (system_resources_.available_ram_bytes >= requirements.min_ram_bytes) {
                score += 10;
            } else {
                score -= 30;
            }
        }
        
        // Check tensor cores
        if (requirements.requires_tensor_cores && device.supports_tensor_cores) {
            score += 20;
        }
        
        // Check compute units
        if (requirements.min_compute_units > 0 && device.compute_units >= requirements.min_compute_units) {
            score += 10;
        }
        
        // Check required CPU features
        bool all_features = true;
        for (const auto& req_feature : requirements.required_cpu_features) {
            bool found = false;
            for (const auto& cpu_feature : system_resources_.cpu_features) {
                if (cpu_feature == req_feature) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                all_features = false;
                break;
            }
        }
        if (all_features) score += 10;
        
        if (score > best_score) {
            best_score = score;
            best_device = device.name;
        }
    }
    
    if (best_device.empty()) {
        return std::unexpected("No suitable device found for model requirements");
    }
    
    return best_device;
}

std::expected<CompatibilityResult, std::string> ComputeResourceManager::check_model_compatibility(const ModelRequirements& requirements) const {
    std::lock_guard<std::mutex> lock(resources_mutex_);
    
    CompatibilityResult result;
    result.model_name = requirements.model_name;
    
    // Check RAM
    if (system_resources_.available_ram_bytes < requirements.min_ram_bytes) {
        result.missing_requirements.push_back(
            "Insufficient RAM: need " + std::to_string(requirements.min_ram_bytes / (1024*1024*1024)) + 
            "GB, have " + std::to_string(system_resources_.available_ram_bytes / (1024*1024*1024)) + "GB available"
        );
    } else if (system_resources_.available_ram_bytes < requirements.recommended_ram_bytes) {
        result.warnings.push_back(
            "RAM below recommended: " + std::to_string(system_resources_.available_ram_bytes / (1024*1024*1024)) + 
            "GB available, " + std::to_string(requirements.recommended_ram_bytes / (1024*1024*1024)) + "GB recommended"
        );
    }
    
    // Check VRAM if GPU required
    if (requirements.requires_gpu || requirements.min_vram_bytes > 0) {
        bool has_gpu = false;
        uint64_t max_free_vram = 0;
        
        for (const auto& device : system_resources_.devices) {
            if (device.type >= DeviceType::GPU_NVIDIA && device.type <= DeviceType::GPU_APPLE) {
                has_gpu = true;
                if (device.free_memory_bytes > max_free_vram) {
                    max_free_vram = device.free_memory_bytes;
                }
            }
        }
        
        if (!has_gpu) {
            result.missing_requirements.push_back("GPU required but none detected");
        } else if (max_free_vram < requirements.min_vram_bytes) {
            result.missing_requirements.push_back(
                "Insufficient VRAM: need " + std::to_string(requirements.min_vram_bytes / (1024*1024*1024)) + 
                "GB, max available " + std::to_string(max_free_vram / (1024*1024*1024)) + "GB"
            );
        } else if (max_free_vram < requirements.recommended_vram_bytes) {
            result.warnings.push_back(
                "VRAM below recommended: " + std::to_string(max_free_vram / (1024*1024*1024)) + 
                "GB available, " + std::to_string(requirements.recommended_vram_bytes / (1024*1024*1024)) + "GB recommended"
            );
        }
    }
    
    // Check CPU features
    for (const auto& req_feature : requirements.required_cpu_features) {
        bool found = false;
        for (const auto& cpu_feature : system_resources_.cpu_features) {
            if (cpu_feature == req_feature) {
                found = true;
                break;
            }
        }
        if (!found) {
            result.missing_requirements.push_back("Missing CPU feature: " + req_feature);
        }
    }
    
    // Check tensor cores requirement
    if (requirements.requires_tensor_cores) {
        bool has_tensor_cores = false;
        for (const auto& device : system_resources_.devices) {
            if (device.supports_tensor_cores) {
                has_tensor_cores = true;
                break;
            }
        }
        if (!has_tensor_cores) {
            result.warnings.push_back("Tensor cores recommended but not available");
        }
    }
    
    // Determine compatibility and performance tier
    if (result.missing_requirements.empty()) {
        result.compatible = true;
        
        if (result.warnings.empty()) {
            result.performance_tier = CompatibilityResult::PerformanceTier::OPTIMAL;
        } else {
            result.performance_tier = CompatibilityResult::PerformanceTier::ADEQUATE;
        }
    } else {
        result.compatible = false;
        result.performance_tier = CompatibilityResult::PerformanceTier::INCOMPATIBLE;
    }
    
    // Estimate performance (very rough)
    if (result.compatible) {
        // Find best device and estimate
        auto device_result = select_best_device(requirements);
        if (device_result) {
            for (const auto& device : system_resources_.devices) {
                if (device.name == *device_result) {
                    if (device.type >= DeviceType::GPU_NVIDIA && device.type <= DeviceType::GPU_APPLE) {
                        // GPU: rough estimate based on memory bandwidth and compute units
                        result.estimated_tokens_per_second = device.compute_units * 100; // Very rough
                    } else {
                        // CPU: rough estimate based on cores and frequency
                        result.estimated_tokens_per_second = device.compute_units * device.clock_rate_mhz / 1000;
                    }
                    break;
                }
            }
        }
        
        // If no estimate, use defaults
        if (result.estimated_tokens_per_second == 0) {
            result.estimated_tokens_per_second = system_resources_.cpu_threads * 50; // ~50 tok/s per thread
        }
    }
    
    // Estimate memory usage
    result.estimated_memory_usage_bytes = requirements.model_size_bytes + requirements.min_ram_bytes;
    
    return result;
}

std::vector<CompatibilityResult> ComputeResourceManager::check_models_compatibility(const std::vector<ModelRequirements>& requirements) const {
    std::vector<CompatibilityResult> results;
    results.reserve(requirements.size());
    for (const auto& req : requirements) {
        auto result = check_model_compatibility(req);
        if (result) {
            results.push_back(*result);
        } else {
            CompatibilityResult r;
            r.model_name = req.model_name;
            r.compatible = false;
            r.performance_tier = CompatibilityResult::PerformanceTier::INCOMPATIBLE;
            r.missing_requirements.push_back(result.error());
            results.push_back(r);
        }
    }
    return results;
}

ResourceSnapshot ComputeResourceManager::take_snapshot() {
    ResourceSnapshot snapshot;
    snapshot.timestamp = std::chrono::system_clock::now();
    
    // RAM
    struct sysinfo si;
    if (sysinfo(&si) == 0) {
        snapshot.ram_used_bytes = static_cast<uint64_t>(si.totalram - si.freeram) * si.mem_unit;
        snapshot.ram_available_bytes = static_cast<uint64_t>(si.freeram) * si.mem_unit;
        snapshot.swap_used_bytes = static_cast<uint64_t>(si.totalswap - si.freeswap) * si.mem_unit;
    }
    
    // CPU utilization (simplified - would need /proc/stat for accurate)
    snapshot.cpu_utilization = 0.0f; // Placeholder
    
    // Device memory and utilization
    std::lock_guard<std::mutex> lock(resources_mutex_);
    for (const auto& device : system_resources_.devices) {
        if (device.type >= DeviceType::GPU_NVIDIA && device.type <= DeviceType::GPU_APPLE) {
            snapshot.device_memory_used[device.name] = device.total_memory_bytes - device.free_memory_bytes;
            snapshot.device_utilization[device.name] = 0.0f; // Placeholder
        }
    }
    
    return snapshot;
}

void ComputeResourceManager::start_monitoring(std::chrono::milliseconds interval) {
    if (monitoring_active_) return;
    
    monitoring_active_ = true;
    monitoring_interval_ = interval;
    
    // In a real implementation, this would start a background thread
    // For now, just mark as active
    std::printf("[COMPUTE] Resource monitoring started (interval: %ld ms)\n", interval.count());
}

void ComputeResourceManager::stop_monitoring() {
    monitoring_active_ = false;
    std::printf("[COMPUTE] Resource monitoring stopped\n");
}

std::vector<ResourceSnapshot> ComputeResourceManager::get_recent_snapshots(size_t count) const {
    std::lock_guard<std::mutex> lock(history_mutex_);
    std::vector<ResourceSnapshot> result;
    
    size_t start = snapshot_history_.size() > count ? snapshot_history_.size() - count : 0;
    for (size_t i = start; i < snapshot_history_.size(); ++i) {
        result.push_back(snapshot_history_[i]);
    }
    
    return result;
}

std::expected<InferenceSession, std::string> ComputeResourceManager::create_session(const std::string& model_name, const std::string& device_name) {
    std::lock_guard<std::mutex> lock(sessions_mutex_);
    
    std::string session_id = "session_" + std::to_string(
        std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()
        ).count()
    );
    
    InferenceSession session;
    session.session_id = session_id;
    session.model_name = model_name;
    session.device_name = device_name.empty() ? "auto" : device_name;
    session.started_at = std::chrono::system_clock::now();
    session.active = true;
    
    sessions_[session_id] = std::move(session);
    return sessions_[session_id];
}

void ComputeResourceManager::end_session(const std::string& session_id) {
    std::lock_guard<std::mutex> lock(sessions_mutex_);
    auto it = sessions_.find(session_id);
    if (it != sessions_.end()) {
        it->second.active = false;
        it->second.total_inference_time = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now() - it->second.started_at
        );
    }
}

InferenceSession* ComputeResourceManager::get_session(const std::string& session_id) {
    std::lock_guard<std::mutex> lock(sessions_mutex_);
    auto it = sessions_.find(session_id);
    return it != sessions_.end() ? &it->second : nullptr;
}

const InferenceSession* ComputeResourceManager::get_session(const std::string& session_id) const {
    std::lock_guard<std::mutex> lock(sessions_mutex_);
    auto it = sessions_.find(session_id);
    return it != sessions_.end() ? &it->second : nullptr;
}

std::vector<InferenceSession> ComputeResourceManager::list_sessions(bool active_only) const {
    std::lock_guard<std::mutex> lock(sessions_mutex_);
    std::vector<InferenceSession> result;
    for (const auto& [id, session] : sessions_) {
        if (!active_only || session.active) {
            result.push_back(session);
        }
    }
    return result;
}

void ComputeResourceManager::set_ram_limit(uint64_t max_bytes) {
    ram_limit_ = max_bytes;
}

void ComputeResourceManager::set_vram_limit(uint64_t max_bytes) {
    vram_limit_ = max_bytes;
}

void ComputeResourceManager::set_cpu_limit(float max_utilization) {
    cpu_limit_ = std::clamp(max_utilization, 0.0f, 1.0f);
}

bool ComputeResourceManager::check_resource_limits(const ModelRequirements& requirements) const {
    if (ram_limit_ > 0 && requirements.min_ram_bytes > ram_limit_) {
        return false;
    }
    if (vram_limit_ > 0 && requirements.min_vram_bytes > vram_limit_) {
        return false;
    }
    return true;
}

std::expected<void, std::string> ComputeResourceManager::configure_android_environment() {
    if (!is_android_environment()) {
        return std::unexpected("Not running on Android");
    }
    
    // Set up Termux-specific paths
    if (is_termux_environment()) {
        const char* home = std::getenv("HOME");
        if (home) {
            cache_directory_ = std::string(home) + "/.cache/ai-flowstation/models";
        }
    }
    
    // Check for storage permission
    if (!std::filesystem::exists("/sdcard")) {
        return std::unexpected("External storage not accessible");
    }
    
    std::printf("[COMPUTE] Android environment configured\n");
    return {};
}

std::expected<void, std::string> ComputeResourceManager::configure_proot_environment() {
    if (!is_proot_environment()) {
        return std::unexpected("Not running in PRoot");
    }
    
    // In PRoot, we may have limited access to /proc, /sys
    // Use fallback detection methods
    
    std::printf("[COMPUTE] PRoot environment configured\n");
    return {};
}

bool ComputeResourceManager::is_android_environment() const {
    return system_resources_.is_android;
}

bool ComputeResourceManager::is_termux_environment() const {
    return system_resources_.is_termux;
}

bool ComputeResourceManager::is_proot_environment() const {
    return system_resources_.is_proot;
}

std::expected<std::string, std::string> ComputeResourceManager::get_model_cache_path(const std::string& model_name) const {
    std::string path = cache_directory_ + "/" + model_name;
    if (!std::filesystem::exists(path)) {
        return std::unexpected("Model not in cache: " + model_name);
    }
    return path;
}

uint64_t ComputeResourceManager::get_cache_size_bytes() const {
    uint64_t total = 0;
    try {
        for (const auto& entry : std::filesystem::recursive_directory_iterator(cache_directory_)) {
            if (entry.is_regular_file()) {
                total += entry.file_size();
            }
        }
    } catch (const std::exception& e) {
        std::fprintf(stderr, "[COMPUTE] Error calculating cache size: %s\n", e.what());
    }
    return total;
}

void ComputeResourceManager::set_cache_limit(uint64_t max_bytes) {
    cache_limit_ = max_bytes;
}

std::expected<void, std::string> ComputeResourceManager::clean_cache(uint64_t target_free_bytes) {
    // Get all model directories with their sizes and last access times
    struct ModelDirInfo {
        std::string path;
        uint64_t size;
        std::chrono::system_clock::time_point last_access;
    };
    
    std::vector<ModelDirInfo> models;
    
    try {
        for (const auto& entry : std::filesystem::directory_iterator(cache_directory_)) {
            if (entry.is_directory()) {
                ModelDirInfo info;
                info.path = entry.path().string();
                info.size = 0;
                info.last_access = std::chrono::system_clock::from_time_t(entry.last_write_time().time_since_epoch().count());
                
                for (const auto& file : std::filesystem::recursive_directory_iterator(entry.path())) {
                    if (file.is_regular_file()) {
                        info.size += file.file_size();
                    }
                }
                
                models.push_back(info);
            }
        }
    } catch (const std::exception& e) {
        return std::unexpected("Failed to scan cache: " + std::string(e.what()));
    }
    
    // Sort by last access (oldest first)
    std::sort(models.begin(), models.end(), [](const ModelDirInfo& a, const ModelDirInfo& b) {
        return a.last_access < b.last_access;
    });
    
    // Remove oldest until we have enough space
    uint64_t current_size = 0;
    for (const auto& m : models) current_size += m.size;
    
    uint64_t available_space = 0;
    struct statvfs stat;
    if (statvfs(cache_directory_.c_str(), &stat) == 0) {
        available_space = static_cast<uint64_t>(stat.f_bavail) * stat.f_frsize;
    }
    
    for (const auto& model : models) {
        if (available_space >= target_free_bytes) break;
        
        try {
            std::filesystem::remove_all(model.path);
            available_space += model.size;
            std::printf("[COMPUTE] Removed cached model: %s (freed %lu MB)\n", model.path.c_str(), model.size / (1024*1024));
        } catch (const std::exception& e) {
            std::fprintf(stderr, "[COMPUTE] Failed to remove %s: %s\n", model.path.c_str(), e.what());
        }
    }
    
    return {};
}

std::string ComputeResourceManager::read_file(const std::string& path) const {
    std::ifstream file(path);
    if (!file) return "";
    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

std::vector<std::string> ComputeResourceManager::read_lines(const std::string& path) const {
    std::vector<std::string> lines;
    std::ifstream file(path);
    std::string line;
    while (std::getline(file, line)) {
        lines.push_back(line);
    }
    return lines;
}

uint64_t ComputeResourceManager::parse_meminfo_value(const std::string& line, const std::string& key) const {
    size_t pos = line.find(key);
    if (pos == std::string::npos) return 0;
    pos += key.length();
    while (pos < line.size() && std::isspace(line[pos])) pos++;
    size_t end = line.find(' ', pos);
    if (end == std::string::npos) end = line.size();
    std::string value = line.substr(pos, end - pos);
    return std::stoull(value);
}

// ═══════════════════════════════════════════════════════════════════════════════
// ModelRequirementsDatabase Implementation
// ═══════════════════════════════════════════════════════════════════════════════

ModelRequirementsDatabase::ModelRequirementsDatabase() {
    // Register built-in model requirements
    register_requirements("llama-3-8b-q4_k_m", llama_3_8b_q4());
    register_requirements("llama-3-70b-q4_k_m", llama_3_70b_q4());
    register_requirements("mistral-7b-q4_k_m", mistral_7b_q4());
    register_requirements("phi-3-mini-q4_k_m", phi_3_mini_q4());
    register_requirements("gemma-2b-q4_k_m", gemma_2b_q4());
    register_requirements("gemma-7b-q4_k_m", gemma_7b_q4());
}

std::optional<ModelRequirements> ModelRequirementsDatabase::get_requirements(const std::string& model_name) const {
    std::lock_guard<std::mutex> lock(db_mutex_);
    auto it = requirements_.find(model_name);
    if (it != requirements_.end()) {
        return it->second;
    }
    return std::nullopt;
}

void ModelRequirementsDatabase::register_requirements(const std::string& model_name, const ModelRequirements& requirements) {
    std::lock_guard<std::mutex> lock(db_mutex_);
    requirements_[model_name] = requirements;
}

std::vector<std::string> ModelRequirementsDatabase::list_known_models() const {
    std::lock_guard<std::mutex> lock(db_mutex_);
    std::vector<std::string> names;
    for (const auto& [name, req] : requirements_) {
        names.push_back(name);
    }
    return names;
}

ModelRequirements ModelRequirementsDatabase::llama_3_8b_q4() {
    return ModelRequirements{
        "llama-3-8b-q4_k_m",
        6ULL * 1024 * 1024 * 1024,   // 6GB min RAM
        8ULL * 1024 * 1024 * 1024,   // 8GB recommended RAM
        6ULL * 1024 * 1024 * 1024,   // 6GB min VRAM
        8ULL * 1024 * 1024 * 1024,   // 8GB recommended VRAM
        0,                            // No specific compute units
        false,                        // Doesn't strictly require GPU
        false,                        // No tensor cores required
        {"avx2", "fma"},             // Required CPU features
        {"cuda", "vulkan", "metal"}, // Optional GPU extensions
        5ULL * 1024 * 1024 * 1024,   // 5GB model size
        "q4_k_m",
        "llama"
    };
}

ModelRequirements ModelRequirementsDatabase::llama_3_70b_q4() {
    return ModelRequirements{
        "llama-3-70b-q4_k_m",
        40ULL * 1024 * 1024 * 1024,  // 40GB min RAM
        48ULL * 1024 * 1024 * 1024,  // 48GB recommended RAM
        40ULL * 1024 * 1024 * 1024,  // 40GB min VRAM
        48ULL * 1024 * 1024 * 1024,  // 48GB recommended VRAM
        0,
        true,                         // Requires GPU
        true,                         // Tensor cores recommended
        {"avx2", "fma"},
        {"cuda", "hip", "vulkan"},
        35ULL * 1024 * 1024 * 1024,  // 35GB model size
        "q4_k_m",
        "llama"
    };
}

ModelRequirements ModelRequirementsDatabase::mistral_7b_q4() {
    return ModelRequirements{
        "mistral-7b-q4_k_m",
        5ULL * 1024 * 1024 * 1024,   // 5GB min RAM
        7ULL * 1024 * 1024 * 1024,   // 7GB recommended RAM
        5ULL * 1024 * 1024 * 1024,   // 5GB min VRAM
        7ULL * 1024 * 1024 * 1024,   // 7GB recommended VRAM
        0,
        false,
        false,
        {"avx2", "fma"},
        {"cuda", "vulkan", "metal"},
        4ULL * 1024 * 1024 * 1024,   // 4GB model size
        "q4_k_m",
        "mistral"
    };
}

ModelRequirements ModelRequirementsDatabase::phi_3_mini_q4() {
    return ModelRequirements{
        "phi-3-mini-q4_k_m",
        3ULL * 1024 * 1024 * 1024,   // 3GB min RAM
        4ULL * 1024 * 1024 * 1024,   // 4GB recommended RAM
        3ULL * 1024 * 1024 * 1024,   // 3GB min VRAM
        4ULL * 1024 * 1024 * 1024,   // 4GB recommended VRAM
        0,
        false,
        false,
        {"avx2", "fma"},
        {"cuda", "vulkan", "metal"},
        2ULL * 1024 * 1024 * 1024,   // 2GB model size
        "q4_k_m",
        "phi"
    };
}

ModelRequirements ModelRequirementsDatabase::gemma_2b_q4() {
    return ModelRequirements{
        "gemma-2b-q4_k_m",
        2ULL * 1024 * 1024 * 1024,   // 2GB min RAM
        3ULL * 1024 * 1024 * 1024,   // 3GB recommended RAM
        2ULL * 1024 * 1024 * 1024,   // 2GB min VRAM
        3ULL * 1024 * 1024 * 1024,   // 3GB recommended VRAM
        0,
        false,
        false,
        {}, // No special CPU features needed for 2B
        {"cuda", "vulkan", "metal"},
        1ULL * 1024 * 1024 * 1024,   // 1GB model size
        "q4_k_m",
        "gemma"
    };
}

ModelRequirements ModelRequirementsDatabase::gemma_7b_q4() {
    return ModelRequirements{
        "gemma-7b-q4_k_m",
        5ULL * 1024 * 1024 * 1024,   // 5GB min RAM
        7ULL * 1024 * 1024 * 1024,   // 7GB recommended RAM
        5ULL * 1024 * 1024 * 1024,   // 5GB min VRAM
        7ULL * 1024 * 1024 * 1024,   // 7GB recommended VRAM
        0,
        false,
        false,
        {"avx2", "fma"},
        {"cuda", "vulkan", "metal"},
        4ULL * 1024 * 1024 * 1024,   // 4GB model size
        "q4_k_m",
        "gemma"
    };
}

ModelRequirementsDatabase& ModelRequirementsDatabase::instance() {
    static ModelRequirementsDatabase db;
    return db;
}

// ═══════════════════════════════════════════════════════════════════════════════
// Factory Functions
// ═══════════════════════════════════════════════════════════════════════════════

std::unique_ptr<ComputeResourceManager> create_compute_resource_manager() {
    return std::make_unique<ComputeResourceManager>();
}

} // namespace native_ai