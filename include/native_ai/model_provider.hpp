#pragma once

#ifndef NATIVE_AI_MODEL_PROVIDER_HPP
#define NATIVE_AI_MODEL_PROVIDER_HPP

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <chrono>
#include <expected>
#include <functional>

// Include PEU adapter for shared_ptr (avoids circular dependency with forward declaration issues)
#include "../peu/peu_adapter.hpp"

namespace native_ai {

// ============================================================================
// Model Provider Interface -- WP3: Native AI & Model Orchestration
// Provider-independent inference abstraction
// AI assists; operator commands -- no autonomous execution
// ============================================================================

// -- Provider Types --
enum class ProviderType : uint8_t {
    LOCAL_LLAMA_CPP = 0,     // Local llama.cpp inference
    LOCAL_ONNX = 1,          // Local ONNX Runtime
    LOCAL_TENSORRT = 2,      // Local TensorRT
    EXTERNAL_OPENAI = 10,    // OpenAI API
    EXTERNAL_ANTHROPIC = 11, // Anthropic API
    EXTERNAL_CUSTOM = 12,    // Custom HTTP endpoint
    EXTERNAL_AZURE = 13,     // Azure OpenAI
    EXTERNAL_GOOGLE = 14,    // Google Vertex AI
    UNKNOWN = 255
};

// -- Model Capabilities --
struct ModelCapabilities {
    uint64_t max_context_tokens = 4096;
    uint64_t max_output_tokens = 2048;
    bool supports_streaming = false;
    bool supports_function_calling = false;
    bool supports_vision = false;
    bool supports_embeddings = false;
    std::vector<std::string> supported_languages;
    std::string architecture; // e.g., "llama", "mistral", "gpt"
    std::string quantization; // e.g., "q4_k_m", "q8_0", "fp16"
};

// -- Inference Request --
struct InferenceRequest {
    std::string request_id;
    std::string model_name;
    std::string prompt;
    std::string system_prompt;
    std::map<std::string, std::string> parameters; // temperature, top_p, etc.
    bool stream = false;
    uint64_t max_tokens = 2048;
    float temperature = 0.7f;
    float top_p = 0.9f;
    std::vector<std::string> stop_sequences;
    std::chrono::milliseconds timeout = std::chrono::seconds(60);
    bool require_green_light = false; // Whether Room 2 GL is needed
};

// -- Inference Response --
struct InferenceResponse {
    std::string request_id;
    std::string model_name;
    std::string content;
    uint64_t prompt_tokens = 0;
    uint64_t completion_tokens = 0;
    uint64_t total_tokens = 0;
    std::string finish_reason; // "stop", "length", "error"
    bool streamed = false;
    std::chrono::milliseconds latency;
    std::string error_message;
};

// -- Streaming Callback --
using StreamCallback = std::function<void(const std::string& token, bool is_final)>;

// -- Model Provider Interface --
class ModelProvider {
public:
    virtual ~ModelProvider() = default;

    // Provider identification
    virtual std::string name() const = 0;
    virtual ProviderType type() const = 0;
    virtual std::string version() const = 0;

    // Model management
    virtual std::vector<std::string> list_models() const = 0;
    virtual std::expected<ModelCapabilities, std::string> get_model_capabilities(const std::string& model_name) const = 0;
    virtual bool is_model_loaded(const std::string& model_name) const = 0;

    // Model lifecycle
    virtual std::expected<void, std::string> load_model(const std::string& model_name, const std::map<std::string, std::string>& config = {}) = 0;
    virtual std::expected<void, std::string> unload_model(const std::string& model_name) = 0;

    // Inference
    virtual std::expected<InferenceResponse, std::string> infer(const InferenceRequest& request) = 0;
    virtual std::expected<void, std::string> infer_stream(const InferenceRequest& request, StreamCallback callback) = 0;

    // Health & status
    virtual bool is_healthy() const = 0;
    virtual std::string get_status() const = 0;
    virtual uint64_t get_memory_usage_bytes() const = 0;

    // Configuration
    virtual std::expected<void, std::string> set_config(const std::map<std::string, std::string>& config) = 0;
    virtual std::map<std::string, std::string> get_config() const = 0;
};

// -- Provider Factory --
class ProviderFactory {
public:
    virtual ~ProviderFactory() = default;

    virtual std::unique_ptr<ModelProvider> create_provider(ProviderType type, const std::map<std::string, std::string>& config) = 0;
    virtual std::vector<ProviderType> supported_types() const = 0;
};

// -- Model Registry (extends ProviderRegistry) --
struct ModelInfo {
    std::string name;
    std::string provider_name;
    ProviderType provider_type;
    ModelCapabilities capabilities;
    bool loaded = false;
    std::map<std::string, std::string> config;
    std::chrono::system_clock::time_point last_used;
    uint64_t usage_count = 0;
};

class ModelRegistry {
public:
    ModelRegistry();

    // Provider management
    std::expected<void, std::string> register_provider(std::unique_ptr<ModelProvider> provider);
    void unregister_provider(const std::string& provider_name);
    ModelProvider* get_provider(const std::string& provider_name);
    const ModelProvider* get_provider(const std::string& provider_name) const;
    std::vector<std::string> list_providers() const;

    // Model management
    std::expected<void, std::string> register_model(const ModelInfo& model);
    void unregister_model(const std::string& model_name);
    const ModelInfo* get_model_info(const std::string& model_name) const;
    std::vector<ModelInfo> list_models() const;
    std::vector<ModelInfo> list_available_models() const; // Only models with healthy providers

    // Model selection
    std::expected<std::string, std::string> select_best_model(const std::string& task_type, const ModelCapabilities& required_caps) const;
    std::expected<std::string, std::string> select_model_for_request(const InferenceRequest& request) const;

    // Usage tracking
    void record_usage(const std::string& model_name, uint64_t tokens);
    std::map<std::string, uint64_t> get_usage_stats() const;

private:
    std::map<std::string, std::unique_ptr<ModelProvider>> providers_;
    std::map<std::string, ModelInfo> models_;
    mutable std::mutex registry_mutex_;
};

// -- Inference Engine (High-level orchestration) --
struct InferenceOptions {
    std::string preferred_model;
    std::string fallback_model;
    bool require_green_light = false; // Room 2 authorization
    uint64_t max_retries = 2;
    std::chrono::milliseconds total_timeout = std::chrono::seconds(120);
};

class InferenceEngine {
public:
    InferenceEngine(ModelRegistry* registry, std::shared_ptr<peu::PEUAdapter> peu_adapter = nullptr);

    // Main inference entry point
    std::expected<InferenceResponse, std::string> execute(const InferenceRequest& request, const InferenceOptions& options = {});

    // Streaming inference
    std::expected<void, std::string> execute_stream(const InferenceRequest& request, StreamCallback callback, const InferenceOptions& options = {});

    // Batch inference
    std::vector<std::expected<InferenceResponse, std::string>> execute_batch(const std::vector<InferenceRequest>& requests, const InferenceOptions& options = {});

    // Engine status
    bool is_healthy() const;
    std::string get_status() const;

private:
    ModelRegistry* registry_;
    std::shared_ptr<peu::PEUAdapter> peu_adapter_;
    mutable std::mutex engine_mutex_;

    std::expected<InferenceResponse, std::string> execute_with_fallback(const InferenceRequest& request, const InferenceOptions& options);
    std::expected<void, std::string> check_authorization(const InferenceRequest& request, const InferenceOptions& options) const;
};

// -- Factory Functions --
std::unique_ptr<ProviderFactory> create_provider_factory();
std::unique_ptr<ModelRegistry> create_model_registry();
std::unique_ptr<InferenceEngine> create_inference_engine(ModelRegistry* registry, std::shared_ptr<peu::PEUAdapter> peu_adapter = nullptr);

} // namespace native_ai

#endif // NATIVE_AI_MODEL_PROVIDER_HPP