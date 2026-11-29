// Compute Resource Tests — WP4: Local Inference & Compute
// Tests for hardware detection, resource constraints, model compatibility

#include "native_ai/compute_resource.hpp"
#include <cstdio>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
#include <thread>

using namespace native_ai;

int main() {
    std::cout << "=== Compute Resource Tests ===" << std::endl;

    // Test 1: Compute Resource Manager Creation
    {
        auto manager = create_compute_resource_manager();
        assert(manager != nullptr);
        std::cout << "[PASS] Compute resource manager creation" << std::endl;
    }

    // Test 2: System Resource Detection
    {
        auto manager = create_compute_resource_manager();
        auto resources_result = manager->detect_system_resources();
        assert(resources_result.has_value());
        
        const SystemResources& resources = *resources_result;
        
        // Check architecture detection
        assert(resources.architecture != Architecture::UNKNOWN);
        std::cout << "[PASS] Architecture detected: " << static_cast<int>(resources.architecture) << std::endl;
        
        // Check CPU detection
        assert(resources.cpu_threads > 0);
        assert(!resources.cpu_model.empty());
        std::cout << "[PASS] CPU detected: " << resources.cpu_model 
                  << " (" << resources.cpu_threads << " threads)" << std::endl;
        
        // Check memory detection
        assert(resources.total_ram_bytes > 0);
        assert(resources.available_ram_bytes > 0);
        std::cout << "[PASS] Memory detected: " 
                  << resources.total_ram_bytes / (1024*1024*1024) << "GB total, "
                  << resources.available_ram_bytes / (1024*1024*1024) << "GB available" << std::endl;
        
        // Check OS detection
        assert(!resources.os_name.empty());
        std::cout << "[PASS] OS detected: " << resources.os_name 
                  << " " << resources.os_version << std::endl;
    }

    // Test 3: Device Detection
    {
        auto manager = create_compute_resource_manager();
        manager->detect_system_resources();
        
        auto devices = manager->list_devices();
        assert(!devices.empty());
        std::cout << "[PASS] Devices detected: " << devices.size() << std::endl;
        
        // Should have at least CPU
        [[maybe_unused]] bool has_cpu = false;
        for (const auto& device : devices) {
            if (device.type == DeviceType::CPU) {
                has_cpu = true;
                assert(device.compute_units > 0);
                assert(device.total_memory_bytes > 0);
                std::cout << "    CPU: " << device.name << " (" << device.compute_units << " cores)" << std::endl;
            }
        }
        assert(has_cpu);
    }

    // Test 4: Device Selection
    {
        auto manager = create_compute_resource_manager();
        manager->detect_system_resources();
        
        ModelRequirements req;
        req.model_name = "test-model";
        req.min_ram_bytes = 2ULL * 1024 * 1024 * 1024; // 2GB
        req.recommended_ram_bytes = 4ULL * 1024 * 1024 * 1024; // 4GB
        req.requires_gpu = false;
        
        auto device_result = manager->select_best_device(req);
        assert(device_result.has_value());
        std::cout << "[PASS] Device selection: " << *device_result << std::endl;
        
        // Test GPU-required model
        req.requires_gpu = true;
        req.min_vram_bytes = 4ULL * 1024 * 1024 * 1024;
        auto gpu_device_result = manager->select_best_device(req);
        // May or may not have GPU, both are valid
        std::cout << "[PASS] GPU device selection: " 
                  << (gpu_device_result.has_value() ? *gpu_device_result : "none available (CPU fallback)") << std::endl;
    }

    // Test 5: Model Compatibility Check
    {
        auto manager = create_compute_resource_manager();
        manager->detect_system_resources();
        
        // Test with a small model that should be compatible
        ModelRequirements small_model;
        small_model.model_name = "gemma-2b-q4_k_m";
        small_model.min_ram_bytes = 1ULL * 1024 * 1024 * 1024;  // 1GB to ensure compatibility
        small_model.recommended_ram_bytes = 2ULL * 1024 * 1024 * 1024;
        small_model.min_vram_bytes = 0;  // No GPU required
        small_model.recommended_vram_bytes = 0;
        small_model.requires_gpu = false;
        small_model.model_size_bytes = 1ULL * 1024 * 1024 * 1024;
        
        auto compat_result = manager->check_model_compatibility(small_model);
        assert(compat_result.has_value());
        assert(compat_result->compatible == true);
        assert(compat_result->performance_tier != CompatibilityResult::PerformanceTier::INCOMPATIBLE);
        std::cout << "[PASS] Small model compatibility: " 
                  << static_cast<int>(compat_result->performance_tier) 
                  << " (est. " << compat_result->estimated_tokens_per_second << " tok/s)" << std::endl;
        
        // Test with a large model that requires GPU
        ModelRequirements large_model;
        large_model.model_name = "llama-3-70b-q4_k_m";
        large_model.min_ram_bytes = 40ULL * 1024 * 1024 * 1024;
        large_model.recommended_ram_bytes = 48ULL * 1024 * 1024 * 1024;
        large_model.min_vram_bytes = 40ULL * 1024 * 1024 * 1024;
        large_model.recommended_vram_bytes = 48ULL * 1024 * 1024 * 1024;
        large_model.requires_gpu = true;
        large_model.requires_tensor_cores = true;
        large_model.model_size_bytes = 35ULL * 1024 * 1024 * 1024;
        
        std::cout << "DEBUG: Checking large model compatibility..." << std::endl;
        auto large_compat = manager->check_model_compatibility(large_model);
        std::cout << "DEBUG: Large model compatibility check returned" << std::endl;
        assert(large_compat.has_value());
        // Should be incompatible on most systems without 40GB+ VRAM
        std::cout << "[PASS] Large model compatibility: compatible=" << large_compat->compatible
                  << ", tier=" << static_cast<int>(large_compat->performance_tier) << std::endl;
        if (!large_compat->compatible) {
            for (const auto& missing : large_compat->missing_requirements) {
                std::cout << "    Missing: " << missing << std::endl;
            }
        }
    }

    // Test 6: Model Requirements Database
    {
        auto& db = ModelRequirementsDatabase::instance();
        
        auto llama_8b = db.get_requirements("llama-3-8b-q4_k_m");
        assert(llama_8b.has_value());
        assert(llama_8b->model_name == "llama-3-8b-q4_k_m");
        assert(llama_8b->min_ram_bytes > 0);
        assert(llama_8b->architecture == "llama");
        assert(llama_8b->quantization == "q4_k_m");
        std::cout << "[PASS] Model database: llama-3-8b-q4_k_m" << std::endl;
        
        auto mistral = db.get_requirements("mistral-7b-q4_k_m");
        assert(mistral.has_value());
        assert(mistral->architecture == "mistral");
        std::cout << "[PASS] Model database: mistral-7b-q4_k_m" << std::endl;
        
        auto phi = db.get_requirements("phi-3-mini-q4_k_m");
        assert(phi.has_value());
        assert(phi->architecture == "phi");
        std::cout << "[PASS] Model database: phi-3-mini-q4_k_m" << std::endl;
        
        auto gemma_2b = db.get_requirements("gemma-2b-q4_k_m");
        assert(gemma_2b.has_value());
        assert(gemma_2b->architecture == "gemma");
        std::cout << "[PASS] Model database: gemma-2b-q4_k_m" << std::endl;
        
        auto gemma_7b = db.get_requirements("gemma-7b-q4_k_m");
        assert(gemma_7b.has_value());
        std::cout << "[PASS] Model database: gemma-7b-q4_k_m" << std::endl;
        
        auto unknown = db.get_requirements("unknown-model");
        assert(!unknown.has_value());
        std::cout << "[PASS] Model database: unknown model correctly returns null" << std::endl;
        
        auto known_models = db.list_known_models();
        assert(known_models.size() >= 6);
        std::cout << "[PASS] Model database: " << known_models.size() << " known models" << std::endl;
    }

    // Test 7: Resource Limits
    {
        auto manager = create_compute_resource_manager();
        manager->detect_system_resources();
        
        ModelRequirements req;
        req.min_ram_bytes = 4ULL * 1024 * 1024 * 1024;
        req.min_vram_bytes = 4ULL * 1024 * 1024 * 1024;
        
        // No limits set - should pass
        assert(manager->check_resource_limits(req) == true);
        std::cout << "[PASS] Resource limits: no limits" << std::endl;
        
        // Set RAM limit below requirement
        manager->set_ram_limit(2ULL * 1024 * 1024 * 1024);
        assert(manager->check_resource_limits(req) == false);
        std::cout << "[PASS] Resource limits: RAM limit enforced" << std::endl;
        
        // Set VRAM limit below requirement
        manager->set_ram_limit(0); // Unlimited RAM
        manager->set_vram_limit(2ULL * 1024 * 1024 * 1024);
        assert(manager->check_resource_limits(req) == false);
        std::cout << "[PASS] Resource limits: VRAM limit enforced" << std::endl;
        
        // Reset limits
        manager->set_ram_limit(0);
        manager->set_vram_limit(0);
        assert(manager->check_resource_limits(req) == true);
        std::cout << "[PASS] Resource limits: limits reset" << std::endl;
    }

    // Test 8: Session Management
    {
        auto manager = create_compute_resource_manager();
        
        auto session_result = manager->create_session("llama-3-8b-q4_k_m", "auto");
        assert(session_result.has_value());
        std::string session_id = session_result->session_id;
        std::cout << "[PASS] Session created: " << session_id << std::endl;
        
        // Get session
        [[maybe_unused]] auto* session = manager->get_session(session_id);
        assert(session != nullptr);
        assert(session->model_name == "llama-3-8b-q4_k_m");
        assert(session->active == true);
        std::cout << "[PASS] Session retrieved" << std::endl;
        
        // List sessions
        auto sessions = manager->list_sessions(true);
        assert(sessions.size() == 1);
        std::cout << "[PASS] Session listing" << std::endl;
        
        // End session
        manager->end_session(session_id);
        session = manager->get_session(session_id);
        assert(session != nullptr);
        assert(session->active == false);
        assert(session->total_inference_time.count() >= 0);
        std::cout << "[PASS] Session ended" << std::endl;
    }

    // Test 9: Resource Monitoring
    {
        auto manager = create_compute_resource_manager();
        
        auto snapshot = manager->take_snapshot();
        assert(snapshot.timestamp.time_since_epoch().count() > 0);
        (void)snapshot.ram_used_bytes;
        (void)snapshot.ram_available_bytes;
        std::cout << "[PASS] Resource snapshot: " 
                  << snapshot.ram_used_bytes / (1024*1024) << "MB used, "
                  << snapshot.ram_available_bytes / (1024*1024) << "MB available" << std::endl;
        
        manager->start_monitoring(std::chrono::milliseconds(100));
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        manager->stop_monitoring();
        std::cout << "[PASS] Monitoring start/stop" << std::endl;
    }

    // Test 10: Environment Detection
    {
        auto manager = create_compute_resource_manager();
        manager->detect_system_resources();
        
        const auto& resources = manager->get_system_resources();
        
        // These will be false in most test environments, but should not crash
        std::cout << "[PASS] Environment detection:" << std::endl;
        std::cout << "    Android: " << (resources.is_android ? "yes" : "no") << std::endl;
        std::cout << "    Termux: " << (resources.is_termux ? "yes" : "no") << std::endl;
        std::cout << "    PRoot: " << (resources.is_proot ? "yes" : "no") << std::endl;
        std::cout << "    Container: " << (resources.is_container ? "yes" : "no") 
                  << " (" << resources.container_runtime << ")" << std::endl;
    }

    // Test 11: Cache Management
    {
        auto manager = create_compute_resource_manager();
        
        // Cache directory should exist
        uint64_t cache_size = manager->get_cache_size_bytes();
        std::cout << "[PASS] Cache size: " << cache_size << " bytes" << std::endl;
        
        // Set cache limit
        manager->set_cache_limit(10ULL * 1024 * 1024 * 1024); // 10GB
        std::cout << "[PASS] Cache limit set" << std::endl;
    }

    // Test 12: Batch Compatibility Check
    {
        auto manager = create_compute_resource_manager();
        manager->detect_system_resources();
        
        std::vector<ModelRequirements> models = {
            ModelRequirements{"gemma-2b-q4_k_m", 2ULL*1024*1024*1024, 3ULL*1024*1024*1024, 2ULL*1024*1024*1024, 3ULL*1024*1024*1024, 0, false, false, {}, {}, 1ULL*1024*1024*1024, "q4_k_m", "gemma"},
            ModelRequirements{"mistral-7b-q4_k_m", 5ULL*1024*1024*1024, 7ULL*1024*1024*1024, 5ULL*1024*1024*1024, 7ULL*1024*1024*1024, 0, false, false, {}, {}, 4ULL*1024*1024*1024, "q4_k_m", "mistral"},
            ModelRequirements{"llama-3-70b-q4_k_m", 40ULL*1024*1024*1024, 48ULL*1024*1024*1024, 40ULL*1024*1024*1024, 48ULL*1024*1024*1024, 0, true, true, {}, {}, 35ULL*1024*1024*1024, "q4_k_m", "llama"}
        };
        
        auto results = manager->check_models_compatibility(models);
        assert(results.size() == 3);
        
        for (const auto& r : results) {
            std::cout << "    " << r.model_name << ": compatible=" << r.compatible 
                      << ", tier=" << static_cast<int>(r.performance_tier) << std::endl;
        }
        std::cout << "[PASS] Batch compatibility check" << std::endl;
    }

    // Test 13: Android/Termux/PRoot Configuration
    {
        auto manager = create_compute_resource_manager();
        
        // These should return "not in environment" errors gracefully
        auto android_result = manager->configure_android_environment();
        // Either succeeds (if on Android) or returns error
        std::cout << "[PASS] Android config: " << (android_result.has_value() ? "configured" : "not on Android") << std::endl;
        
        auto proot_result = manager->configure_proot_environment();
        std::cout << "[PASS] PRoot config: " << (proot_result.has_value() ? "configured" : "not in PRoot") << std::endl;
    }

    std::cout << "\n=== All Compute Resource Tests PASSED ===" << std::endl;
    return 0;
}