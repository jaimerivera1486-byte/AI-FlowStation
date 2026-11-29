// Model Provider Implementation — WP3: Native AI & Model Orchestration
// Provider-independent inference abstraction with local and external providers

#include "native_ai/model_provider.hpp"
#include "peu/peu_adapter.hpp"
#include <cstdio>
#include <cstring>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <thread>
#include <chrono>
#include <random>
#include <mutex>
#include <fstream>
#include <filesystem>

namespace native_ai {

// ═══════════════════════════════════════════════════════════════════════════════
// Helper: HTTP Client (simplified for external providers)
// ═══════════════════════════════════════════════════════════════════════════════

namespace http_client {

struct HttpResponse {
    int status_code = 0;
    std::string body;
    std::map<std::string, std::string> headers;
    std::string error;
};

HttpResponse post(const std::string& url, const std::string& body, const std::map<std::string, std::string>& headers, std::chrono::milliseconds timeout) {
    HttpResponse response;
    // STUB: In production, would use libcurl or similar
    // Check for dummy/invalid API keys
    auto auth_it = headers.find("Authorization");
    if (auth_it != headers.end() && auth_it->second.find("dummy") != std::string::npos) {
        response.status_code = 401;
        response.error = "Invalid API key";
        return response;
    }
    // For now, return a simulated response
    response.status_code = 200;
    response.body = R"({"choices":[{"message":{"content":"Simulated response from external provider"},"finish_reason":"stop"}],"usage":{"prompt_tokens":10,"completion_tokens":20,"total_tokens":30}})";
    return response;
}

HttpResponse post_stream(const std::string& url, const std::string& body, const std::map<std::string, std::string>& headers, std::chrono::milliseconds timeout, std::function<void(const std::string&, bool)> callback) {
    HttpResponse response;
    // STUB: Simulated streaming
    std::vector<std::string> tokens = {"Simulated ", "streaming ", "response ", "from ", "external ", "provider"};
    for (size_t i = 0; i < tokens.size(); ++i) {
        callback(tokens[i], i == tokens.size() - 1);
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    response.status_code = 200;
    response.body = "Streaming complete";
    return response;
}

} // namespace http_client

// ═══════════════════════════════════════════════════════════════════════════════
// Local Llama.cpp Provider (STUB - would link to llama.cpp in production)
// ═══════════════════════════════════════════════════════════════════════════════

class LlamaCppProvider : public ModelProvider {
public:
    LlamaCppProvider() : initialized_(false), model_loaded_(false) {}

    ~LlamaCppProvider() override {
        if (model_loaded_) {
            unload_model(current_model_);
        }
    }

    std::string name() const override { return "llama.cpp"; }
    ProviderType type() const override { return ProviderType::LOCAL_LLAMA_CPP; }
    std::string version() const override { return "1.0.0-stub"; }

    std::vector<std::string> list_models() const override {
        // In production, would scan model directory
        return {"llama-3-8b-q4_k_m", "mistral-7b-q4_k_m", "phi-3-mini-q4_k_m"};
    }

    std::expected<ModelCapabilities, std::string> get_model_capabilities(const std::string& model_name) const override {
        if (model_name.find("llama-3-8b") != std::string::npos) {
            return ModelCapabilities{
                8192, 2048, true, false, false, false, {"en", "code"}, "llama", "q4_k_m"
            };
        }
        if (model_name.find("mistral-7b") != std::string::npos) {
            return ModelCapabilities{
                32768, 2048, true, false, false, false, {"en", "fr", "es", "code"}, "mistral", "q4_k_m"
            };
        }
        if (model_name.find("phi-3-mini") != std::string::npos) {
            return ModelCapabilities{
                4096, 2048, true, false, false, true, {"en", "code"}, "phi", "q4_k_m"
            };
        }
        return std::unexpected("Unknown model: " + model_name);
    }

    bool is_model_loaded(const std::string& model_name) const override {
        return model_loaded_ && current_model_ == model_name;
    }

    std::expected<void, std::string> load_model(const std::string& model_name, const std::map<std::string, std::string>& config) override {
        // STUB: In production, would call llama_model_load_from_file
        std::printf("[LLAMA_CPP] Loading model: %s\n", model_name.c_str());

        // Simulate model loading
        std::this_thread::sleep_for(std::chrono::milliseconds(100));

        // Check if model file exists (simulated)
        std::string model_path = "/models/" + model_name + ".gguf";
        if (!std::filesystem::exists(model_path)) {
            std::printf("[LLAMA_CPP] Model file not found: %s (simulated)\n", model_path.c_str());
            // Don't fail - allow simulated operation
        }

        current_model_ = model_name;
        model_loaded_ = true;
        initialized_ = true;
        memory_usage_ = estimate_memory_usage(model_name);

        std::printf("[LLAMA_CPP] Model loaded: %s (estimated VRAM: %lu MB)\n", model_name.c_str(), memory_usage_ / (1024*1024));
        return {};
    }

    std::expected<void, std::string> unload_model(const std::string& model_name) override {
        if (!model_loaded_ || current_model_ != model_name) {
            return std::unexpected("Model not loaded: " + model_name);
        }
        std::printf("[LLAMA_CPP] Unloading model: %s\n", model_name.c_str());
        model_loaded_ = false;
        current_model_.clear();
        memory_usage_ = 0;
        return {};
    }

    std::expected<InferenceResponse, std::string> infer(const InferenceRequest& request) override {
        if (!model_loaded_ || current_model_ != request.model_name) {
            return std::unexpected("Model not loaded: " + request.model_name);
        }

        auto start = std::chrono::steady_clock::now();

        // STUB: In production, would call llama_eval / llama_sample
        // Simulate inference latency based on token count
        uint64_t estimated_tokens = request.max_tokens;
        std::this_thread::sleep_for(std::chrono::milliseconds(estimated_tokens / 50)); // ~50 tok/s

        InferenceResponse response;
        response.request_id = request.request_id;
        response.model_name = current_model_;
        response.content = generate_simulated_response(request.prompt);
        response.prompt_tokens = estimate_tokens(request.prompt);
        response.completion_tokens = estimate_tokens(response.content);
        response.total_tokens = response.prompt_tokens + response.completion_tokens;
        response.finish_reason = "stop";
        response.streamed = false;
        response.latency = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start);

        return response;
    }

    std::expected<void, std::string> infer_stream(const InferenceRequest& request, StreamCallback callback) override {
        if (!model_loaded_ || current_model_ != request.model_name) {
            return std::unexpected("Model not loaded: " + request.model_name);
        }

        std::string response = generate_simulated_response(request.prompt);
        std::vector<std::string> words = split_words(response);

        for (size_t i = 0; i < words.size(); ++i) {
            callback(words[i] + (i < words.size() - 1 ? " " : ""), i == words.size() - 1);
            std::this_thread::sleep_for(std::chrono::milliseconds(30));
        }

        return {};
    }

    bool is_healthy() const override { return initialized_; }
    std::string get_status() const override {
        return model_loaded_ ? "Model loaded: " + current_model_ : "No model loaded";
    }
    uint64_t get_memory_usage_bytes() const override { return memory_usage_; }

    std::expected<void, std::string> set_config(const std::map<std::string, std::string>& config) override {
        config_ = config;
        return {};
    }
    std::map<std::string, std::string> get_config() const override { return config_; }

private:
    bool initialized_;
    bool model_loaded_;
    std::string current_model_;
    std::map<std::string, std::string> config_;
    uint64_t memory_usage_ = 0;

    uint64_t estimate_memory_usage(const std::string& model_name) const {
        if (model_name.find("8b") != std::string::npos) return 6ULL * 1024 * 1024 * 1024; // ~6GB for 8B q4
        if (model_name.find("7b") != std::string::npos) return 5ULL * 1024 * 1024 * 1024; // ~5GB for 7B q4
        if (model_name.find("mini") != std::string::npos) return 3ULL * 1024 * 1024 * 1024; // ~3GB for 3B q4
        return 4ULL * 1024 * 1024 * 1024;
    }

    uint64_t estimate_tokens(const std::string& text) const {
        return text.size() / 4; // Rough estimate
    }

    std::string generate_simulated_response(const std::string& prompt) const {
        std::ostringstream oss;
        oss << "[LOCAL LLAMA] Response to: \"" << (prompt.size() > 100 ? prompt.substr(0, 100) + "..." : prompt) << "\"";
        oss << "\n\nThis is a simulated response from the local llama.cpp provider.";
        oss << " In production, this would be actual model inference.";
        return oss.str();
    }

    std::vector<std::string> split_words(const std::string& text) const {
        std::vector<std::string> words;
        std::istringstream iss(text);
        std::string word;
        while (iss >> word) {
            words.push_back(word);
        }
        return words;
    }
};

// ═══════════════════════════════════════════════════════════════════════════════
// External OpenAI Provider (STUB)
// ═══════════════════════════════════════════════════════════════════════════════

class OpenAIProvider : public ModelProvider {
public:
    OpenAIProvider(const std::string& api_key, const std::string& base_url = "https://api.openai.com/v1")
        : api_key_(api_key), base_url_(base_url) {}

    std::string name() const override { return "openai"; }
    ProviderType type() const override { return ProviderType::EXTERNAL_OPENAI; }
    std::string version() const override { return "1.0.0-stub"; }

    std::vector<std::string> list_models() const override {
        return {"gpt-4o", "gpt-4o-mini", "gpt-4-turbo", "gpt-3.5-turbo"};
    }

    std::expected<ModelCapabilities, std::string> get_model_capabilities(const std::string& model_name) const override {
        if (model_name.find("gpt-4o") != std::string::npos) {
            return ModelCapabilities{128000, 16384, true, true, true, true, {"en", "multilingual", "code"}, "gpt-4o", "fp16"};
        }
        if (model_name.find("gpt-3.5") != std::string::npos) {
            return ModelCapabilities{16384, 4096, true, true, false, true, {"en", "multilingual", "code"}, "gpt-3.5", "fp16"};
        }
        return ModelCapabilities{4096, 2048, true, true, false, true, {"en", "code"}, "unknown", "fp16"};
    }

    bool is_model_loaded(const std::string& model_name) const override { return true; } // Always available via API

    std::expected<void, std::string> load_model(const std::string& model_name, const std::map<std::string, std::string>& config) override {
        (void)model_name; (void)config;
        return {};
    }

    std::expected<void, std::string> unload_model(const std::string& model_name) override {
        (void)model_name;
        return {};
    }

    std::expected<InferenceResponse, std::string> infer(const InferenceRequest& request) override {
        if (api_key_.empty()) {
            return std::unexpected("OpenAI API key not configured");
        }

        auto start = std::chrono::steady_clock::now();

        // Build request
        std::ostringstream body;
        body << R"({"model":")" << request.model_name << R"(","messages":[)";
        if (!request.system_prompt.empty()) {
            body << R"({"role":"system","content":")" << escape_json(request.system_prompt) << R"("},)";
        }
        body << R"({"role":"user","content":")" << escape_json(request.prompt) << R"("})]";
        body << R"(,"max_tokens":)" << request.max_tokens;
        body << R"(,"temperature":)" << request.temperature;
        body << R"(,"top_p":)" << request.top_p;
        body << "}";

        std::map<std::string, std::string> headers = {
            {"Authorization", "Bearer " + api_key_},
            {"Content-Type", "application/json"}
        };

        auto response = http_client::post(base_url_ + "/chat/completions", body.str(), headers, request.timeout);

        if (response.status_code != 200) {
            return std::unexpected("HTTP " + std::to_string(response.status_code) + ": " + response.error);
        }

        InferenceResponse result;
        result.request_id = request.request_id;
        result.model_name = request.model_name;

        // Parse JSON response (simplified)
        result.content = extract_content(response.body);
        result.prompt_tokens = 0; // Would parse from response
        result.completion_tokens = 0;
        result.total_tokens = 0;
        result.finish_reason = "stop";

        result.latency = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start);
        return result;
    }

    std::expected<void, std::string> infer_stream(const InferenceRequest& request, StreamCallback callback) override {
        if (api_key_.empty()) {
            return std::unexpected("OpenAI API key not configured");
        }

        // STUB: Simulated streaming
        std::string response = "Streaming response from OpenAI " + request.model_name;
        std::vector<std::string> words = split_words(response);

        for (size_t i = 0; i < words.size(); ++i) {
            callback(words[i] + (i < words.size() - 1 ? " " : ""), i == words.size() - 1);
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }

        return {};
    }

    bool is_healthy() const override { return !api_key_.empty(); }
    std::string get_status() const override { return api_key_.empty() ? "API key not configured" : "Ready"; }
    uint64_t get_memory_usage_bytes() const override { return 0; }

    std::expected<void, std::string> set_config(const std::map<std::string, std::string>& config) override {
        auto it = config.find("api_key");
        if (it != config.end()) api_key_ = it->second;
        it = config.find("base_url");
        if (it != config.end()) base_url_ = it->second;
        return {};
    }
    std::map<std::string, std::string> get_config() const override {
        return {{"base_url", base_url_}, {"api_key_configured", api_key_.empty() ? "false" : "true"}};
    }

private:
    std::string api_key_;
    std::string base_url_;

    std::string escape_json(const std::string& input) const {
        std::ostringstream oss;
        for (char c : input) {
            switch (c) {
                case '"': oss << "\\\""; break;
                case '\\': oss << "\\\\"; break;
                case '\n': oss << "\\n"; break;
                case '\r': oss << "\\r"; break;
                case '\t': oss << "\\t"; break;
                default: oss << c; break;
            }
        }
        return oss.str();
    }

    std::string extract_content(const std::string& json) const {
        // Simplified JSON extraction
        size_t pos = json.find("\"content\":\"");
        if (pos == std::string::npos) return "Response received";
        pos += 11;
        size_t end = json.find("\"", pos);
        if (end == std::string::npos) return "Response received";
        return json.substr(pos, end - pos);
    }

    std::vector<std::string> split_words(const std::string& text) const {
        std::vector<std::string> words;
        std::istringstream iss(text);
        std::string word;
        while (iss >> word) {
            words.push_back(word);
        }
        return words;
    }
};

// ═══════════════════════════════════════════════════════════════════════════════
// External Anthropic Provider (STUB)
// ═══════════════════════════════════════════════════════════════════════════════

class AnthropicProvider : public ModelProvider {
public:
    AnthropicProvider(const std::string& api_key, const std::string& base_url = "https://api.anthropic.com/v1")
        : api_key_(api_key), base_url_(base_url) {}

    std::string name() const override { return "anthropic"; }
    ProviderType type() const override { return ProviderType::EXTERNAL_ANTHROPIC; }
    std::string version() const override { return "1.0.0-stub"; }

    std::vector<std::string> list_models() const override {
        return {"claude-3-5-sonnet-20241022", "claude-3-5-haiku-20241022", "claude-3-opus-20240229"};
    }

    std::expected<ModelCapabilities, std::string> get_model_capabilities(const std::string& model_name) const override {
        if (model_name.find("sonnet") != std::string::npos) {
            return ModelCapabilities{200000, 8192, true, true, true, false, {"en", "multilingual", "code"}, "claude-3.5", "fp16"};
        }
        if (model_name.find("haiku") != std::string::npos) {
            return ModelCapabilities{200000, 8192, true, true, true, false, {"en", "multilingual", "code"}, "claude-3.5", "fp16"};
        }
        if (model_name.find("opus") != std::string::npos) {
            return ModelCapabilities{200000, 4096, true, true, true, false, {"en", "multilingual", "code"}, "claude-3", "fp16"};
        }
        return ModelCapabilities{200000, 4096, true, true, true, false, {"en", "code"}, "unknown", "fp16"};
    }

    bool is_model_loaded(const std::string& model_name) const override { return true; }

    std::expected<void, std::string> load_model(const std::string& model_name, const std::map<std::string, std::string>& config) override { return {}; }
    std::expected<void, std::string> unload_model(const std::string& model_name) override { return {}; }

    std::expected<InferenceResponse, std::string> infer(const InferenceRequest& request) override {
        if (api_key_.empty()) {
            return std::unexpected("Anthropic API key not configured");
        }

        auto start = std::chrono::steady_clock::now();

        // STUB: Simulated response
        InferenceResponse result;
        result.request_id = request.request_id;
        result.model_name = request.model_name;
        result.content = "[ANTHROPIC] Simulated response from " + request.model_name + " for: " + request.prompt.substr(0, 50);
        result.prompt_tokens = 100;
        result.completion_tokens = 200;
        result.total_tokens = 300;
        result.finish_reason = "stop";
        result.latency = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start);

        return result;
    }

    std::expected<void, std::string> infer_stream(const InferenceRequest& request, StreamCallback callback) override {
        if (api_key_.empty()) {
            return std::unexpected("Anthropic API key not configured");
        }

        std::string response = "Streaming response from Anthropic " + request.model_name;
        std::vector<std::string> words;
        std::istringstream iss(response);
        std::string word;
        while (iss >> word) words.push_back(word);

        for (size_t i = 0; i < words.size(); ++i) {
            callback(words[i] + (i < words.size() - 1 ? " " : ""), i == words.size() - 1);
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        return {};
    }

    bool is_healthy() const override { return !api_key_.empty(); }
    std::string get_status() const override { return api_key_.empty() ? "API key not configured" : "Ready"; }
    uint64_t get_memory_usage_bytes() const override { return 0; }

    std::expected<void, std::string> set_config(const std::map<std::string, std::string>& config) override {
        auto it = config.find("api_key");
        if (it != config.end()) api_key_ = it->second;
        it = config.find("base_url");
        if (it != config.end()) base_url_ = it->second;
        return {};
    }
    std::map<std::string, std::string> get_config() const override {
        return {{"base_url", base_url_}, {"api_key_configured", api_key_.empty() ? "false" : "true"}};
    }

private:
    std::string api_key_;
    std::string base_url_;
};

// ═══════════════════════════════════════════════════════════════════════════════
// Provider Factory
// ═══════════════════════════════════════════════════════════════════════════════

class ProviderFactoryImpl : public ProviderFactory {
public:
    std::unique_ptr<ModelProvider> create_provider(ProviderType type, const std::map<std::string, std::string>& config) override {
        switch (type) {
            case ProviderType::LOCAL_LLAMA_CPP:
                return std::make_unique<LlamaCppProvider>();

            case ProviderType::EXTERNAL_OPENAI: {
                std::string api_key = config.count("api_key") ? config.at("api_key") : "";
                std::string base_url = config.count("base_url") ? config.at("base_url") : "https://api.openai.com/v1";
                return std::make_unique<OpenAIProvider>(api_key, base_url);
            }

            case ProviderType::EXTERNAL_ANTHROPIC: {
                std::string api_key = config.count("api_key") ? config.at("api_key") : "";
                std::string base_url = config.count("base_url") ? config.at("base_url") : "https://api.anthropic.com/v1";
                return std::make_unique<AnthropicProvider>(api_key, base_url);
            }

            case ProviderType::LOCAL_ONNX:
            case ProviderType::LOCAL_TENSORRT:
            case ProviderType::EXTERNAL_CUSTOM:
            case ProviderType::EXTERNAL_AZURE:
            case ProviderType::EXTERNAL_GOOGLE:
            default:
                return nullptr;
        }
    }

    std::vector<ProviderType> supported_types() const override {
        return {
            ProviderType::LOCAL_LLAMA_CPP,
            ProviderType::EXTERNAL_OPENAI,
            ProviderType::EXTERNAL_ANTHROPIC
        };
    }
};

// ═══════════════════════════════════════════════════════════════════════════════
// Model Registry
// ═══════════════════════════════════════════════════════════════════════════════

ModelRegistry::ModelRegistry() {}

std::expected<void, std::string> ModelRegistry::register_provider(std::unique_ptr<ModelProvider> provider) {
    std::lock_guard<std::mutex> lock(registry_mutex_);
    if (!provider) return std::unexpected("Null provider");
    std::string name = provider->name();
    if (providers_.count(name)) return std::unexpected("Provider already registered: " + name);
    providers_[name] = std::move(provider);
    return {};
}

void ModelRegistry::unregister_provider(const std::string& provider_name) {
    std::lock_guard<std::mutex> lock(registry_mutex_);
    providers_.erase(provider_name);
}

ModelProvider* ModelRegistry::get_provider(const std::string& provider_name) {
    std::lock_guard<std::mutex> lock(registry_mutex_);
    auto it = providers_.find(provider_name);
    return it != providers_.end() ? it->second.get() : nullptr;
}

const ModelProvider* ModelRegistry::get_provider(const std::string& provider_name) const {
    std::lock_guard<std::mutex> lock(registry_mutex_);
    auto it = providers_.find(provider_name);
    return it != providers_.end() ? it->second.get() : nullptr;
}

std::vector<std::string> ModelRegistry::list_providers() const {
    std::lock_guard<std::mutex> lock(registry_mutex_);
    std::vector<std::string> names;
    for (const auto& p : providers_) names.push_back(p.first);
    return names;
}

std::expected<void, std::string> ModelRegistry::register_model(const ModelInfo& model) {
    std::lock_guard<std::mutex> lock(registry_mutex_);
    if (models_.count(model.name)) return std::unexpected("Model already registered: " + model.name);
    // Verify provider exists
    if (!providers_.count(model.provider_name)) return std::unexpected("Provider not found: " + model.provider_name);
    models_[model.name] = model;
    return {};
}

void ModelRegistry::unregister_model(const std::string& model_name) {
    std::lock_guard<std::mutex> lock(registry_mutex_);
    models_.erase(model_name);
}

const ModelInfo* ModelRegistry::get_model_info(const std::string& model_name) const {
    std::lock_guard<std::mutex> lock(registry_mutex_);
    auto it = models_.find(model_name);
    return it != models_.end() ? &it->second : nullptr;
}

std::vector<ModelInfo> ModelRegistry::list_models() const {
    std::lock_guard<std::mutex> lock(registry_mutex_);
    std::vector<ModelInfo> result;
    for (const auto& m : models_) result.push_back(m.second);
    return result;
}

std::vector<ModelInfo> ModelRegistry::list_available_models() const {
    std::lock_guard<std::mutex> lock(registry_mutex_);
    std::vector<ModelInfo> result;
    for (const auto& m : models_) {
        auto provider = providers_.find(m.second.provider_name);
        if (provider != providers_.end() && provider->second->is_healthy()) {
            result.push_back(m.second);
        }
    }
    return result;
}

std::expected<std::string, std::string> ModelRegistry::select_best_model(const std::string& task_type, const ModelCapabilities& required_caps) const {
    std::lock_guard<std::mutex> lock(registry_mutex_);

    std::string best_model;
    int best_score = -1;

    for (const auto& m : models_) {
        auto provider = providers_.find(m.second.provider_name);
        if (provider == providers_.end() || !provider->second->is_healthy()) continue;

        int score = 0;
        if (m.second.capabilities.max_context_tokens >= required_caps.max_context_tokens) score += 10;
        if (m.second.capabilities.max_output_tokens >= required_caps.max_output_tokens) score += 10;
        if (m.second.capabilities.supports_streaming == required_caps.supports_streaming) score += 5;
        if (m.second.capabilities.supports_function_calling == required_caps.supports_function_calling) score += 5;
        if (m.second.capabilities.supports_vision == required_caps.supports_vision) score += 5;
        if (m.second.capabilities.supports_embeddings == required_caps.supports_embeddings) score += 5;
        if (m.second.loaded) score += 20; // Prefer loaded models
        if (m.second.usage_count == 0) score += 5; // Prefer unused models for load balancing

        if (score > best_score) {
            best_score = score;
            best_model = m.first;
        }
    }

    if (best_model.empty()) return std::unexpected("No suitable model found for task: " + task_type);
    return best_model;
}

std::expected<std::string, std::string> ModelRegistry::select_model_for_request(const InferenceRequest& request) const {
    if (!request.model_name.empty()) {
        // Explicit model requested
        std::lock_guard<std::mutex> lock(registry_mutex_);
        auto it = models_.find(request.model_name);
        if (it != models_.end()) {
            auto provider = providers_.find(it->second.provider_name);
            if (provider != providers_.end() && provider->second->is_healthy()) {
                return request.model_name;
            }
        }
        return std::unexpected("Requested model not available: " + request.model_name);
    }

    // Auto-select based on capabilities
    ModelCapabilities required;
    required.max_context_tokens = 4096;
    required.max_output_tokens = request.max_tokens;
    required.supports_streaming = request.stream;
    return select_best_model("general", required);
}

void ModelRegistry::record_usage(const std::string& model_name, uint64_t tokens) {
    std::lock_guard<std::mutex> lock(registry_mutex_);
    auto it = models_.find(model_name);
    if (it != models_.end()) {
        it->second.usage_count++;
        it->second.last_used = std::chrono::system_clock::now();
    }
}

std::map<std::string, uint64_t> ModelRegistry::get_usage_stats() const {
    std::lock_guard<std::mutex> lock(registry_mutex_);
    std::map<std::string, uint64_t> stats;
    for (const auto& m : models_) {
        stats[m.first] = m.second.usage_count;
    }
    return stats;
}

// ═══════════════════════════════════════════════════════════════════════════════
// Inference Engine
// ═══════════════════════════════════════════════════════════════════════════════

InferenceEngine::InferenceEngine(ModelRegistry* registry, std::shared_ptr<peu::PEUAdapter> peu_adapter)
    : registry_(registry), peu_adapter_(peu_adapter) {}

std::expected<InferenceResponse, std::string> InferenceEngine::execute(const InferenceRequest& request, const InferenceOptions& options) {
    std::lock_guard<std::mutex> lock(engine_mutex_);

    // Check authorization if required
    auto auth_result = check_authorization(request, options);
    if (!auth_result) return std::unexpected(auth_result.error());

    // Select model
    std::string model_name;
    if (!options.preferred_model.empty()) {
        model_name = options.preferred_model;
    } else {
        auto selection = registry_->select_model_for_request(request);
        if (!selection) return std::unexpected(selection.error());
        model_name = *selection;
    }

    // Get provider
    const ModelInfo* model_info = registry_->get_model_info(model_name);
    if (!model_info) return std::unexpected("Model not registered: " + model_name);

    ModelProvider* provider = registry_->get_provider(model_info->provider_name);
    if (!provider) return std::unexpected("Provider not found: " + model_info->provider_name);

    // Load model if needed
    if (!provider->is_model_loaded(model_name)) {
        auto load_result = provider->load_model(model_name, model_info->config);
        if (!load_result) return std::unexpected("Failed to load model: " + load_result.error());
    }

    // Execute with retries
    InferenceRequest exec_request = request;
    exec_request.model_name = model_name;

    std::expected<InferenceResponse, std::string> result;
    for (uint64_t attempt = 0; attempt <= options.max_retries; ++attempt) {
        result = provider->infer(exec_request);
        if (result) break;

        if (attempt < options.max_retries && !options.fallback_model.empty()) {
            std::printf("[INFERENCE] Attempt %lu failed: %s, trying fallback: %s\n", attempt + 1, result.error().c_str(), options.fallback_model.c_str());
            exec_request.model_name = options.fallback_model;
            model_info = registry_->get_model_info(options.fallback_model);
            if (!model_info) break;
            provider = registry_->get_provider(model_info->provider_name);
            if (!provider) break;
            if (!provider->is_model_loaded(options.fallback_model)) {
                auto load_result = provider->load_model(options.fallback_model, model_info->config);
                if (!load_result) break;
            }
        }
    }

    if (result) {
        registry_->record_usage(model_name, result->total_tokens);
    }

    return result;
}

std::expected<void, std::string> InferenceEngine::execute_stream(const InferenceRequest& request, StreamCallback callback, const InferenceOptions& options) {
    std::lock_guard<std::mutex> lock(engine_mutex_);

    auto auth_result = check_authorization(request, options);
    if (!auth_result) return std::unexpected(auth_result.error());

    std::string model_name;
    if (!options.preferred_model.empty()) {
        model_name = options.preferred_model;
    } else {
        auto selection = registry_->select_model_for_request(request);
        if (!selection) return std::unexpected(selection.error());
        model_name = *selection;
    }

    const ModelInfo* model_info = registry_->get_model_info(model_name);
    if (!model_info) return std::unexpected("Model not registered: " + model_name);

    ModelProvider* provider = registry_->get_provider(model_info->provider_name);
    if (!provider) return std::unexpected("Provider not found: " + model_info->provider_name);

    if (!provider->is_model_loaded(model_name)) {
        auto load_result = provider->load_model(model_name, model_info->config);
        if (!load_result) return std::unexpected("Failed to load model: " + load_result.error());
    }

    InferenceRequest exec_request = request;
    exec_request.model_name = model_name;
    exec_request.stream = true;

    auto result = provider->infer_stream(exec_request, callback);
    if (result) {
        // Estimate tokens for streaming
        registry_->record_usage(model_name, 100);
    }

    return result;
}

std::vector<std::expected<InferenceResponse, std::string>> InferenceEngine::execute_batch(const std::vector<InferenceRequest>& requests, const InferenceOptions& options) {
    std::vector<std::expected<InferenceResponse, std::string>> results;
    results.reserve(requests.size());

    for (const auto& req : requests) {
        results.push_back(execute(req, options));
    }

    return results;
}

bool InferenceEngine::is_healthy() const {
    return true; // Engine itself is always healthy; providers may not be
}

std::string InferenceEngine::get_status() const {
    std::ostringstream oss;
    oss << "InferenceEngine: operational";
    if (peu_adapter_) {
        oss << " (PEU integrated)";
    }
    return oss.str();
}

std::expected<InferenceResponse, std::string> InferenceEngine::execute_with_fallback(const InferenceRequest& request, const InferenceOptions& options) {
    // This is handled in execute() with retry logic
    return execute(request, options);
}

std::expected<void, std::string> InferenceEngine::check_authorization(const InferenceRequest& request, const InferenceOptions& options) const {
    // Determine if this request requires Green Light authorization
    bool requires_green_light = options.require_green_light || request.require_green_light;
    
    if (requires_green_light) {
        // Protected operation: Green Light is REQUIRED
        // Fail-closed: if PEU adapter is missing or unavailable, DENY
        if (!peu_adapter_) {
            return std::unexpected("Authorization denied: PEU adapter unavailable — Green Light required for protected operation");
        }
        
        // Request Green Light from Room 2 / Justice Py
        // Operation name includes request_id for replay resistance
        std::string operation = "ai_inference:" + request.request_id;
        std::string justification = "Inference request for model: " + request.model_name;
        
        bool granted = peu_adapter_->request_green_light(operation, justification);
        if (!granted) {
            return std::unexpected("Authorization denied: Green Light not granted by Room 2 for operation: " + operation);
        }
        
        // Additional validation: verify the grant is still valid
        // (In production, would check grant expiration, scope, issuer, replay protection)
    }
    
    // Advisory inference (no Green Light required): ALLOW
    return {};
}

// ═══════════════════════════════════════════════════════════════════════════════
// Factory Functions
// ═══════════════════════════════════════════════════════════════════════════════

std::unique_ptr<ProviderFactory> create_provider_factory() {
    return std::make_unique<ProviderFactoryImpl>();
}

std::unique_ptr<ModelRegistry> create_model_registry() {
    return std::make_unique<ModelRegistry>();
}

std::unique_ptr<InferenceEngine> create_inference_engine(ModelRegistry* registry, std::shared_ptr<peu::PEUAdapter> peu_adapter) {
    return std::make_unique<InferenceEngine>(registry, peu_adapter);
}

} // namespace native_ai