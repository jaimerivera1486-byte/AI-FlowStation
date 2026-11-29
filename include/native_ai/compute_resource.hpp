#pragma once

#ifndef NATIVE_AI_COMPUTE_RESOURCE_HPP
#define NATIVE_AI_COMPUTE_RESOURCE_HPP

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <chrono>
#include <expected>
#include <optional>

namespace native_ai {

// ============================================================================
// Compute Resource Detection & Management — WP4: Local Inference & Compute
// Hardware capability detection, resource constraints, model compatibility
// Supports Android/Termux, Debian PRoot, and standard Linux environments
// ============================================================================

// -- Hardware Architecture --
enum class Architecture : uint8_t {
    X86_64 = 0,
    ARM64 = 1,
    ARM32 = 2,
    RISCV64 = 3,
    UNKNOWN = 255
};

// -- Compute Device Types --
enum class DeviceType : uint8_t {
    CPU = 0,
    GPU_NVIDIA = 1,
    GPU_AMD = 2,
    GPU_INTEL = 3,
    GPU_APPLE = 4,      // Apple Neural Engine / Metal
    NPU = 5,            // Neural Processing Unit
    TPU = 6,            // Tensor Processing Unit
    UNKNOWN_DEVICE = 255
};

// -- Device Capabilities --
struct DeviceCapabilities {
    DeviceType type = DeviceType::UNKNOWN_DEVICE;
    std::string name;
    std::string vendor;
    std::string driver_version;
    uint64_t total_memory_bytes = 0;
    uint64_t free_memory_bytes = 0;
    uint32_t compute_units = 0;          // CUDA cores, shader cores, etc.
    uint32_t clock_rate_mhz = 0;
    bool supports_fp16 = false;
    bool supports_fp32 = true;
    bool supports_int8 = false;
    bool supports_int4 = false;
    bool supports_bf16 = false;
    bool supports_tensor_cores = false;
    std::vector<std::string> supported_extensions;
};

// -- System Resources --
struct SystemResources {
    Architecture architecture = Architecture::UNKNOWN;
    std::string os_name;
    std::string os_version;
    std::string kernel_version;
    
    // CPU info
    std::string cpu_model;
    uint32_t cpu_cores = 0;
    uint32_t cpu_threads = 0;
    uint64_t cpu_freq_mhz = 0;
    std::vector<std::string> cpu_features; // AVX, AVX2, AVX512, NEON, SVE, etc.
    
    // Memory
    uint64_t total_ram_bytes = 0;
    uint64_t available_ram_bytes = 0;
    uint64_t swap_total_bytes = 0;
    uint64_t swap_free_bytes = 0;
    
    // Devices
    std::vector<DeviceCapabilities> devices;
    
    // Environment
    bool is_android = false;
    bool is_termux = false;
    bool is_proot = false;
    bool is_container = false;
    std::string container_runtime; // docker, podman, proot, etc.
    
    // Storage
    uint64_t disk_free_bytes = 0;
    std::string disk_fs_type;
};

// -- Model Resource Requirements --
struct ModelRequirements {
    std::string model_name;
    uint64_t min_ram_bytes = 0;           // Minimum RAM for model weights
    uint64_t recommended_ram_bytes = 0;   // Recommended RAM for good performance
    uint64_t min_vram_bytes = 0;          // Minimum VRAM (if GPU)
    uint64_t recommended_vram_bytes = 0;  // Recommended VRAM
    uint32_t min_compute_units = 0;       // Minimum compute capability
    bool requires_gpu = false;
    bool requires_tensor_cores = false;
    std::vector<std::string> required_cpu_features; // AVX2, NEON, etc.
    std::vector<std::string> required_extensions;   // CUDA, Vulkan, Metal, etc.
    uint64_t model_size_bytes = 0;        // Model file size on disk
    std::string quantization;             // q4_k_m, q8_0, fp16, etc.
    std::string architecture;             // llama, mistral, gpt, etc.
};

// -- Compatibility Check Result --
struct CompatibilityResult {
    bool compatible = false;
    std::string model_name;
    std::vector<std::string> missing_requirements;
    std::vector<std::string> warnings;
    enum class PerformanceTier {
        OPTIMAL,    // All requirements met, hardware acceleration available
        ADEQUATE,   // Requirements met, may use CPU fallback
        MARGINAL,   // Meets minimum but performance will be poor
        INCOMPATIBLE // Does not meet minimum requirements
    } performance_tier = PerformanceTier::INCOMPATIBLE;
    uint64_t estimated_tokens_per_second = 0;
    uint64_t estimated_memory_usage_bytes = 0;
};

// -- Resource Monitor --
struct ResourceSnapshot {
    std::chrono::system_clock::time_point timestamp;
    uint64_t ram_used_bytes = 0;
    uint64_t ram_available_bytes = 0;
    uint64_t swap_used_bytes = 0;
    std::map<std::string, uint64_t> device_memory_used; // device_name -> bytes
    std::map<std::string, float> device_utilization;    // device_name -> 0.0-1.0
    float cpu_utilization = 0.0f; // 0.0-1.0
    float cpu_temperature_celsius = 0.0f;
};

// -- Inference Session --
struct InferenceSession {
    std::string session_id;
    std::string model_name;
    std::string device_name;
    std::chrono::system_clock::time_point started_at;
    uint64_t peak_ram_usage = 0;
    uint64_t peak_vram_usage = 0;
    uint64_t total_tokens_generated = 0;
    std::chrono::milliseconds total_inference_time;
    std::vector<ResourceSnapshot> resource_history;
    bool active = true;
};

// -- Compute Resource Manager --
class ComputeResourceManager {
public:
    ComputeResourceManager();
    
    // System detection
    std::expected<SystemResources, std::string> detect_system_resources();
    const SystemResources& get_system_resources() const;
    void refresh_resources();
    
    // Device management
    std::vector<DeviceCapabilities> list_devices(DeviceType type = DeviceType::UNKNOWN_DEVICE) const;
    std::expected<DeviceCapabilities, std::string> get_device(const std::string& device_name) const;
    std::expected<std::string, std::string> select_best_device(const ModelRequirements& requirements) const;
    
    // Model compatibility
    std::expected<CompatibilityResult, std::string> check_model_compatibility(const ModelRequirements& requirements) const;
    std::vector<CompatibilityResult> check_models_compatibility(const std::vector<ModelRequirements>& requirements) const;
    
    // Resource monitoring
    ResourceSnapshot take_snapshot();
    void start_monitoring(std::chrono::milliseconds interval = std::chrono::seconds(1));
    void stop_monitoring();
    std::vector<ResourceSnapshot> get_recent_snapshots(size_t count = 60) const;
    
    // Session management
    std::expected<InferenceSession, std::string> create_session(const std::string& model_name, const std::string& device_name = "");
    void end_session(const std::string& session_id);
    InferenceSession* get_session(const std::string& session_id);
    const InferenceSession* get_session(const std::string& session_id) const;
    std::vector<InferenceSession> list_sessions(bool active_only = true) const;
    
    // Resource limits & constraints
    void set_ram_limit(uint64_t max_bytes);
    void set_vram_limit(uint64_t max_bytes);
    void set_cpu_limit(float max_utilization); // 0.0-1.0
    bool check_resource_limits(const ModelRequirements& requirements) const;
    
    // Android/Termux/PRoot specific
    std::expected<void, std::string> configure_android_environment();
    std::expected<void, std::string> configure_proot_environment();
    bool is_android_environment() const;
    bool is_termux_environment() const;
    bool is_proot_environment() const;
    
    // Model download/cache management
    std::expected<std::string, std::string> get_model_cache_path(const std::string& model_name) const;
    uint64_t get_cache_size_bytes() const;
    void set_cache_limit(uint64_t max_bytes);
    std::expected<void, std::string> clean_cache(uint64_t target_free_bytes);

private:
    SystemResources system_resources_;
    mutable std::mutex resources_mutex_;
    
    std::map<std::string, InferenceSession> sessions_;
    mutable std::mutex sessions_mutex_;
    
    std::vector<ResourceSnapshot> snapshot_history_;
    mutable std::mutex history_mutex_;
    bool monitoring_active_ = false;
    std::chrono::milliseconds monitoring_interval_;
    
    uint64_t ram_limit_ = 0;          // 0 = unlimited
    uint64_t vram_limit_ = 0;         // 0 = unlimited
    float cpu_limit_ = 1.0f;          // 1.0 = unlimited
    uint64_t cache_limit_ = 0;        // 0 = unlimited
    std::string cache_directory_;
    
    // Platform-specific detection
    void detect_architecture();
    void detect_cpu();
    void detect_memory();
    void detect_devices();
    void detect_environment();
    void detect_storage();
    
    // Helper functions
    std::string read_file(const std::string& path) const;
    std::vector<std::string> read_lines(const std::string& path) const;
    uint64_t parse_meminfo_value(const std::string& line, const std::string& key) const;
    DeviceCapabilities detect_nvidia_gpu() const;
    DeviceCapabilities detect_amd_gpu() const;
    DeviceCapabilities detect_intel_gpu() const;
    DeviceCapabilities detect_apple_gpu() const;
};

// -- Model Requirements Database (Built-in for common models) --
class ModelRequirementsDatabase {
public:
    static ModelRequirementsDatabase& instance();
    
    std::optional<ModelRequirements> get_requirements(const std::string& model_name) const;
    void register_requirements(const std::string& model_name, const ModelRequirements& requirements);
    std::vector<std::string> list_known_models() const;
    
    // Built-in requirements for common models
    static ModelRequirements llama_3_8b_q4();
    static ModelRequirements llama_3_70b_q4();
    static ModelRequirements mistral_7b_q4();
    static ModelRequirements phi_3_mini_q4();
    static ModelRequirements gemma_2b_q4();
    static ModelRequirements gemma_7b_q4();

private:
    ModelRequirementsDatabase();
    std::map<std::string, ModelRequirements> requirements_;
    mutable std::mutex db_mutex_;
};

// -- Factory Functions --
std::unique_ptr<ComputeResourceManager> create_compute_resource_manager();

} // namespace native_ai

#endif // NATIVE_AI_COMPUTE_RESOURCE_HPP