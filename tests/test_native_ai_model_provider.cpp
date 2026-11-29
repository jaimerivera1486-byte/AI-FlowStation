// Native AI Model Provider Tests — WP3
// Tests for model provider registry, inference engine, and provider adapters

#include "native_ai/model_provider.hpp"
#include <cstdio>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

using namespace native_ai;

int main() {
    std::cout << "=== Native AI Model Provider Tests ===" << std::endl;

    // Test 1: Provider Factory
    {
        auto factory = create_provider_factory();
        assert(factory != nullptr);

        auto types = factory->supported_types();
        assert(!types.empty());
        [[maybe_unused]] bool has_llama = false, has_openai = false, has_anthropic = false;
        for (auto t : types) {
            if (t == ProviderType::LOCAL_LLAMA_CPP) has_llama = true;
            if (t == ProviderType::EXTERNAL_OPENAI) has_openai = true;
            if (t == ProviderType::EXTERNAL_ANTHROPIC) has_anthropic = true;
        }
        assert(has_llama);
        assert(has_openai);
        assert(has_anthropic);
        std::cout << "[PASS] Provider factory creation and supported types" << std::endl;
    }

    // Test 2: Llama.cpp Provider
    {
        auto factory = create_provider_factory();
        auto provider = factory->create_provider(ProviderType::LOCAL_LLAMA_CPP, {});
        assert(provider != nullptr);
        assert(provider->name() == "llama.cpp");
        assert(provider->type() == ProviderType::LOCAL_LLAMA_CPP);

        auto models = provider->list_models();
        assert(!models.empty());
        assert(std::find(models.begin(), models.end(), "llama-3-8b-q4_k_m") != models.end());

        // Test model capabilities
        auto caps = provider->get_model_capabilities("llama-3-8b-q4_k_m");
        assert(caps.has_value());
        assert(caps->max_context_tokens == 8192);
        assert(caps->architecture == "llama");

        // Test load/unload
        auto load_result = provider->load_model("llama-3-8b-q4_k_m", {});
        assert(load_result.has_value());
        assert(provider->is_model_loaded("llama-3-8b-q4_k_m"));
        assert(provider->get_memory_usage_bytes() > 0);

        auto unload_result = provider->unload_model("llama-3-8b-q4_k_m");
        assert(unload_result.has_value());
        assert(!provider->is_model_loaded("llama-3-8b-q4_k_m"));

        std::cout << "[PASS] Llama.cpp provider lifecycle" << std::endl;
    }

    // Test 3: OpenAI Provider
    {
        auto factory = create_provider_factory();
        std::map<std::string, std::string> config = {{"api_key", "test-key-123"}};
        auto provider = factory->create_provider(ProviderType::EXTERNAL_OPENAI, config);
        assert(provider != nullptr);
        assert(provider->name() == "openai");
        assert(provider->type() == ProviderType::EXTERNAL_OPENAI);
        assert(provider->is_healthy());

        auto models = provider->list_models();
        assert(std::find(models.begin(), models.end(), "gpt-4o") != models.end());

        auto caps = provider->get_model_capabilities("gpt-4o");
        assert(caps.has_value());
        assert(caps->supports_vision);
        assert(caps->supports_function_calling);
        assert(caps->max_context_tokens == 128000);

        std::cout << "[PASS] OpenAI provider" << std::endl;
    }

    // Test 4: Anthropic Provider
    {
        auto factory = create_provider_factory();
        std::map<std::string, std::string> config = {{"api_key", "test-key-456"}};
        auto provider = factory->create_provider(ProviderType::EXTERNAL_ANTHROPIC, config);
        assert(provider != nullptr);
        assert(provider->name() == "anthropic");
        assert(provider->type() == ProviderType::EXTERNAL_ANTHROPIC);
        assert(provider->is_healthy());

        auto models = provider->list_models();
        assert(std::find(models.begin(), models.end(), "claude-3-5-sonnet-20241022") != models.end());

        auto caps = provider->get_model_capabilities("claude-3-5-sonnet-20241022");
        assert(caps.has_value());
        assert(caps->max_context_tokens == 200000);
        assert(caps->supports_vision);

        std::cout << "[PASS] Anthropic provider" << std::endl;
    }

    // Test 5: Model Registry
    {
        auto registry = create_model_registry();
        auto factory = create_provider_factory();

        // Register providers
        auto llama_provider = factory->create_provider(ProviderType::LOCAL_LLAMA_CPP, {});
        auto openai_provider = factory->create_provider(ProviderType::EXTERNAL_OPENAI, {{"api_key", "test"}});

        assert(registry->register_provider(std::move(llama_provider)).has_value());
        assert(registry->register_provider(std::move(openai_provider)).has_value());

        auto providers = registry->list_providers();
        assert(providers.size() == 2);
        assert(std::find(providers.begin(), providers.end(), "llama.cpp") != providers.end());
        assert(std::find(providers.begin(), providers.end(), "openai") != providers.end());

        // Load a model for llama.cpp provider to make it healthy
        auto* llama_provider_ptr = registry->get_provider("llama.cpp");
        assert(llama_provider_ptr != nullptr);
        assert(llama_provider_ptr->load_model("llama-3-8b-q4_k_m", {}).has_value());

        // Register models
        ModelInfo llama_model;
        llama_model.name = "llama-3-8b-q4_k_m";
        llama_model.provider_name = "llama.cpp";
        llama_model.provider_type = ProviderType::LOCAL_LLAMA_CPP;
        llama_model.capabilities = ModelCapabilities{8192, 2048, true, false, false, false, {"en", "code"}, "llama", "q4_k_m"};

        ModelInfo gpt4o_model;
        gpt4o_model.name = "gpt-4o";
        gpt4o_model.provider_name = "openai";
        gpt4o_model.provider_type = ProviderType::EXTERNAL_OPENAI;
        gpt4o_model.capabilities = ModelCapabilities{128000, 16384, true, true, true, true, {"en", "multilingual", "code"}, "gpt-4o", "fp16"};

        assert(registry->register_model(llama_model).has_value());
        assert(registry->register_model(gpt4o_model).has_value());

        auto models = registry->list_models();
        assert(models.size() == 2);

        auto available = registry->list_available_models();
        assert(available.size() == 2);

        // Get model info
        const ModelInfo* info = registry->get_model_info("llama-3-8b-q4_k_m");
        assert(info != nullptr);
        assert(info->provider_name == "llama.cpp");

        std::cout << "[PASS] Model registry operations" << std::endl;
    }

    // Test 6: Model Selection
    {
        auto registry = create_model_registry();
        auto factory = create_provider_factory();

        auto llama_provider = factory->create_provider(ProviderType::LOCAL_LLAMA_CPP, {});
        auto openai_provider = factory->create_provider(ProviderType::EXTERNAL_OPENAI, {{"api_key", "test"}});

        registry->register_provider(std::move(llama_provider));
        registry->register_provider(std::move(openai_provider));

        ModelInfo llama_model;
        llama_model.name = "llama-3-8b-q4_k_m";
        llama_model.provider_name = "llama.cpp";
        llama_model.provider_type = ProviderType::LOCAL_LLAMA_CPP;
        llama_model.capabilities = ModelCapabilities{8192, 2048, true, false, false, false, {"en", "code"}, "llama", "q4_k_m"};

        ModelInfo gpt4o_model;
        gpt4o_model.name = "gpt-4o";
        gpt4o_model.provider_name = "openai";
        gpt4o_model.provider_type = ProviderType::EXTERNAL_OPENAI;
        gpt4o_model.capabilities = ModelCapabilities{128000, 16384, true, true, true, true, {"en", "multilingual", "code"}, "gpt-4o", "fp16"};

        registry->register_model(llama_model);
        registry->register_model(gpt4o_model);

        // Select by explicit model name
        InferenceRequest req1;
        req1.model_name = "gpt-4o";
        auto selected = registry->select_model_for_request(req1);
        assert(selected.has_value());
        assert(*selected == "gpt-4o");

        // Auto-select for streaming
        InferenceRequest req2;
        req2.stream = true;
        req2.max_tokens = 1000;
        selected = registry->select_model_for_request(req2);
        assert(selected.has_value()); // Should find a streaming-capable model

        // Select best for task
        ModelCapabilities required;
        required.max_context_tokens = 100000;
        required.supports_vision = true;
        auto best = registry->select_best_model("vision_task", required);
        assert(best.has_value());
        assert(*best == "gpt-4o"); // Only gpt-4o supports vision

        std::cout << "[PASS] Model selection logic" << std::endl;
    }

    // Test 7: Inference Engine
    {
        auto registry = create_model_registry();
        auto factory = create_provider_factory();

        auto llama_provider = factory->create_provider(ProviderType::LOCAL_LLAMA_CPP, {});
        registry->register_provider(std::move(llama_provider));

        // Load model for llama.cpp provider
        auto* llama_provider_ptr = registry->get_provider("llama.cpp");
        assert(llama_provider_ptr != nullptr);
        assert(llama_provider_ptr->load_model("llama-3-8b-q4_k_m", {}).has_value());

        ModelInfo llama_model;
        llama_model.name = "llama-3-8b-q4_k_m";
        llama_model.provider_name = "llama.cpp";
        llama_model.provider_type = ProviderType::LOCAL_LLAMA_CPP;
        llama_model.capabilities = ModelCapabilities{8192, 2048, true, false, false, false, {"en", "code"}, "llama", "q4_k_m"};

        registry->register_model(llama_model);

        // Create inference engine
        auto engine = create_inference_engine(registry.get());
        assert(engine != nullptr);
        assert(engine->is_healthy());

        // Execute inference
        InferenceRequest request;
        request.request_id = "test-001";
        request.model_name = "llama-3-8b-q4_k_m";
        request.prompt = "What is the capital of France?";
        request.max_tokens = 100;

        InferenceOptions options;
        options.max_retries = 1;

        auto response = engine->execute(request, options);
        if (!response.has_value()) {
            std::cout << "DEBUG: execute error: " << response.error() << std::endl;
        }
        assert(response.has_value());
        assert(response->request_id == "test-001");
        assert(response->model_name == "llama-3-8b-q4_k_m");
        assert(!response->content.empty());
        assert(response->finish_reason == "stop");
        assert(response->total_tokens > 0);
        assert(response->latency.count() > 0);

        std::cout << "[PASS] Inference engine execution" << std::endl;
        std::cout << "    Response: " << response->content.substr(0, 80) << "..." << std::endl;
        std::cout << "    Tokens: " << response->total_tokens << ", Latency: " << response->latency.count() << "ms" << std::endl;
    }

    // Test 8: Streaming Inference
    {
        auto registry = create_model_registry();
        auto factory = create_provider_factory();

        auto llama_provider = factory->create_provider(ProviderType::LOCAL_LLAMA_CPP, {});
        registry->register_provider(std::move(llama_provider));

        // Load model for llama.cpp provider
        auto* llama_provider_ptr = registry->get_provider("llama.cpp");
        assert(llama_provider_ptr != nullptr);
        assert(llama_provider_ptr->load_model("llama-3-8b-q4_k_m", {}).has_value());

        ModelInfo llama_model;
        llama_model.name = "llama-3-8b-q4_k_m";
        llama_model.provider_name = "llama.cpp";
        llama_model.provider_type = ProviderType::LOCAL_LLAMA_CPP;
        llama_model.capabilities = ModelCapabilities{8192, 2048, true, false, false, false, {"en", "code"}, "llama", "q4_k_m"};

        registry->register_model(llama_model);

        auto engine = create_inference_engine(registry.get());

        InferenceRequest request;
        request.request_id = "test-stream-001";
        request.model_name = "llama-3-8b-q4_k_m";
        request.prompt = "Count to 5";
        request.max_tokens = 50;
        request.stream = true;

        std::string accumulated;
        bool stream_completed = false;

        auto stream_result = engine->execute_stream(request, [&](const std::string& token, bool is_final) {
            accumulated += token;
            if (is_final) stream_completed = true;
        }, {});

        assert(stream_result.has_value());
        assert(stream_completed);
        assert(!accumulated.empty());

        std::cout << "[PASS] Streaming inference" << std::endl;
        std::cout << "    Accumulated: " << accumulated.substr(0, 80) << "..." << std::endl;
    }

    // Test 9: Batch Inference
    {
        auto registry = create_model_registry();
        auto factory = create_provider_factory();

        auto llama_provider = factory->create_provider(ProviderType::LOCAL_LLAMA_CPP, {});
        registry->register_provider(std::move(llama_provider));

        // Load model for llama.cpp provider
        auto* llama_provider_ptr = registry->get_provider("llama.cpp");
        assert(llama_provider_ptr != nullptr);
        assert(llama_provider_ptr->load_model("llama-3-8b-q4_k_m", {}).has_value());

        ModelInfo llama_model;
        llama_model.name = "llama-3-8b-q4_k_m";
        llama_model.provider_name = "llama.cpp";
        llama_model.provider_type = ProviderType::LOCAL_LLAMA_CPP;
        llama_model.capabilities = ModelCapabilities{8192, 2048, true, false, false, false, {"en", "code"}, "llama", "q4_k_m"};

        registry->register_model(llama_model);

        auto engine = create_inference_engine(registry.get());

        std::vector<InferenceRequest> requests;
        for (int i = 0; i < 3; ++i) {
            InferenceRequest req;
            req.request_id = "batch-" + std::to_string(i);
            req.model_name = "llama-3-8b-q4_k_m";
            req.prompt = "Question " + std::to_string(i);
            req.max_tokens = 50;
            requests.push_back(req);
        }

        auto results = engine->execute_batch(requests, {});
        assert(results.size() == 3);
        for (size_t i = 0; i < results.size(); ++i) {
            assert(results[i].has_value());
            assert(results[i]->request_id == "batch-" + std::to_string(i));
        }

        std::cout << "[PASS] Batch inference" << std::endl;
    }

    // Test 10: Usage Tracking
    {
        auto registry = create_model_registry();
        auto factory = create_provider_factory();

        auto llama_provider = factory->create_provider(ProviderType::LOCAL_LLAMA_CPP, {});
        registry->register_provider(std::move(llama_provider));

        // Load model for llama.cpp provider
        auto* llama_provider_ptr = registry->get_provider("llama.cpp");
        assert(llama_provider_ptr != nullptr);
        assert(llama_provider_ptr->load_model("llama-3-8b-q4_k_m", {}).has_value());

        ModelInfo llama_model;
        llama_model.name = "llama-3-8b-q4_k_m";
        llama_model.provider_name = "llama.cpp";
        llama_model.provider_type = ProviderType::LOCAL_LLAMA_CPP;
        llama_model.capabilities = ModelCapabilities{8192, 2048, true, false, false, false, {"en", "code"}, "llama", "q4_k_m"};

        registry->register_model(llama_model);

        auto engine = create_inference_engine(registry.get());

        InferenceRequest request;
        request.request_id = "usage-test-001";
        request.model_name = "llama-3-8b-q4_k_m";
        request.prompt = "Test usage tracking";
        request.max_tokens = 50;

        engine->execute(request, {});
        engine->execute(request, {});

        auto stats = registry->get_usage_stats();
        assert(stats["llama-3-8b-q4_k_m"] == 2);

        std::cout << "[PASS] Usage tracking" << std::endl;
    }

    // Test 11: Provider Failure Handling
    {
        auto registry = create_model_registry();
        auto factory = create_provider_factory();

        // Register OpenAI without API key (will fail)
        auto openai_provider = factory->create_provider(ProviderType::EXTERNAL_OPENAI, {}); // No API key
        registry->register_provider(std::move(openai_provider));

        ModelInfo gpt4o_model;
        gpt4o_model.name = "gpt-4o";
        gpt4o_model.provider_name = "openai";
        gpt4o_model.provider_type = ProviderType::EXTERNAL_OPENAI;
        gpt4o_model.capabilities = ModelCapabilities{128000, 16384, true, true, true, true, {"en", "multilingual", "code"}, "gpt-4o", "fp16"};

        registry->register_model(gpt4o_model);

        auto engine = create_inference_engine(registry.get());

        InferenceRequest request;
        request.request_id = "fail-test-001";
        request.model_name = "gpt-4o";
        request.prompt = "This should fail";
        request.max_tokens = 50;

        InferenceOptions options;
        options.max_retries = 0; // No retries

        auto response = engine->execute(request, options);
        if (!response.has_value()) {
            std::cout << "DEBUG: execute error: " << response.error() << std::endl;
        }
        assert(!response.has_value()); // Should fail due to missing API key (provider not healthy)
        // Provider health check fails first because API key is not configured
        assert(response.error().find("Requested model not available") != std::string::npos);

        std::cout << "[PASS] Provider failure handling" << std::endl;
    }

    // Test 12: Fallback Model
    {
        auto registry = create_model_registry();
        auto factory = create_provider_factory();

        // Primary: OpenAI with dummy key (provider healthy, but inference will fail)
        auto openai_provider = factory->create_provider(ProviderType::EXTERNAL_OPENAI, {{"api_key", "dummy-key"}});
        registry->register_provider(std::move(openai_provider));

        // Fallback: Llama.cpp (will work)
        auto llama_provider = factory->create_provider(ProviderType::LOCAL_LLAMA_CPP, {});
        registry->register_provider(std::move(llama_provider));

        // Load model for llama.cpp provider
        auto* llama_provider_ptr = registry->get_provider("llama.cpp");
        assert(llama_provider_ptr != nullptr);
        assert(llama_provider_ptr->load_model("llama-3-8b-q4_k_m", {}).has_value());

        ModelInfo gpt4o_model;
        gpt4o_model.name = "gpt-4o";
        gpt4o_model.provider_name = "openai";
        gpt4o_model.provider_type = ProviderType::EXTERNAL_OPENAI;
        gpt4o_model.capabilities = ModelCapabilities{128000, 16384, true, true, true, true, {"en", "multilingual", "code"}, "gpt-4o", "fp16"};

        ModelInfo llama_model;
        llama_model.name = "llama-3-8b-q4_k_m";
        llama_model.provider_name = "llama.cpp";
        llama_model.provider_type = ProviderType::LOCAL_LLAMA_CPP;
        llama_model.capabilities = ModelCapabilities{8192, 2048, true, false, false, false, {"en", "code"}, "llama", "q4_k_m"};

        registry->register_model(gpt4o_model);
        registry->register_model(llama_model);

        auto engine = create_inference_engine(registry.get());

        InferenceRequest request;
        request.request_id = "fallback-test-001";
        request.model_name = "gpt-4o"; // Primary
        request.prompt = "Test fallback";
        request.max_tokens = 50;

        InferenceOptions options;
        options.fallback_model = "llama-3-8b-q4_k_m";
        options.max_retries = 1;

        auto response = engine->execute(request, options);
        if (!response.has_value()) {
            std::cout << "DEBUG: execute error: " << response.error() << std::endl;
        } else {
            std::cout << "DEBUG: response model_name: " << response->model_name << std::endl;
        }
        assert(response.has_value()); // Should succeed via fallback
        assert(response->model_name == "llama-3-8b-q4_k_m");

        std::cout << "[PASS] Fallback model handling" << std::endl;
    }

    // Test 13: Authorization Check — Negative: No PEU Adapter (Must DENY)
    {
        auto registry = create_model_registry();
        auto factory = create_provider_factory();

        auto llama_provider = factory->create_provider(ProviderType::LOCAL_LLAMA_CPP, {});
        registry->register_provider(std::move(llama_provider));

        ModelInfo llama_model;
        llama_model.name = "llama-3-8b-q4_k_m";
        llama_model.provider_name = "llama.cpp";
        llama_model.provider_type = ProviderType::LOCAL_LLAMA_CPP;
        llama_model.capabilities = ModelCapabilities{8192, 2048, true, false, false, false, {"en", "code"}, "llama", "q4_k_m"};

        registry->register_model(llama_model);

        // Create engine WITHOUT PEU adapter — protected operation must be DENIED (fail-closed)
        auto engine = create_inference_engine(registry.get(), nullptr);

        InferenceRequest request;
        request.request_id = "auth-neg-test-001";
        request.model_name = "llama-3-8b-q4_k_m";
        request.prompt = "Protected inference without PEU adapter";
        request.max_tokens = 50;
        request.require_green_light = true; // Requires Green Light

        InferenceOptions options;
        options.require_green_light = true;

        auto response = engine->execute(request, options);
        if (!response.has_value()) {
            std::cout << "DEBUG: execute error: " << response.error() << std::endl;
        }
        assert(!response.has_value()); // Must FAIL - fail-closed
        assert(response.error().find("PEU adapter unavailable") != std::string::npos);

        std::cout << "[PASS] Authorization DENIED without PEU adapter (fail-closed)" << std::endl;
    }

    // Test 14: Authorization Check — Positive: With PEU Adapter (Must ALLOW with valid grant)
    {
        auto registry = create_model_registry();
        auto factory = create_provider_factory();

        auto llama_provider = factory->create_provider(ProviderType::LOCAL_LLAMA_CPP, {});
        registry->register_provider(std::move(llama_provider));

        // Load model for llama.cpp provider
        auto* llama_provider_ptr = registry->get_provider("llama.cpp");
        assert(llama_provider_ptr != nullptr);
        assert(llama_provider_ptr->load_model("llama-3-8b-q4_k_m", {}).has_value());

        ModelInfo llama_model;
        llama_model.name = "llama-3-8b-q4_k_m";
        llama_model.provider_name = "llama.cpp";
        llama_model.provider_type = ProviderType::LOCAL_LLAMA_CPP;
        llama_model.capabilities = ModelCapabilities{8192, 2048, true, false, false, false, {"en", "code"}, "llama", "q4_k_m"};

        registry->register_model(llama_model);

        // Create engine WITH PEU adapter — protected operation should be ALLOWED with Green Light
        auto peu_adapter = std::shared_ptr<peu::PEUAdapter>(peu::create_peu_adapter().release());
        auto engine = create_inference_engine(registry.get(), peu_adapter);

        InferenceRequest request;
        request.request_id = "auth-pos-test-001";
        request.model_name = "llama-3-8b-q4_k_m";
        request.prompt = "Protected inference with PEU adapter";
        request.max_tokens = 50;
        request.require_green_light = true;

        InferenceOptions options;
        options.require_green_light = true;

        auto response = engine->execute(request, options);
        if (!response.has_value()) {
            std::cout << "DEBUG: execute error: " << response.error() << std::endl;
        }
        assert(response.has_value()); // Must PASS - Green Light granted by PEU adapter
        assert(response->model_name == "llama-3-8b-q4_k_m");

        std::cout << "[PASS] Authorization ALLOWED with PEU adapter (Green Light granted)" << std::endl;
    }

    // Test 15: Advisory Inference — No Green Light Required (Must ALLOW without PEU)
    {
        auto registry = create_model_registry();
        auto factory = create_provider_factory();

        auto llama_provider = factory->create_provider(ProviderType::LOCAL_LLAMA_CPP, {});
        registry->register_provider(std::move(llama_provider));

        // Load model for llama.cpp provider
        auto* llama_provider_ptr = registry->get_provider("llama.cpp");
        assert(llama_provider_ptr != nullptr);
        assert(llama_provider_ptr->load_model("llama-3-8b-q4_k_m", {}).has_value());

        ModelInfo llama_model;
        llama_model.name = "llama-3-8b-q4_k_m";
        llama_model.provider_name = "llama.cpp";
        llama_model.provider_type = ProviderType::LOCAL_LLAMA_CPP;
        llama_model.capabilities = ModelCapabilities{8192, 2048, true, false, false, false, {"en", "code"}, "llama", "q4_k_m"};

        registry->register_model(llama_model);

        // Create engine WITHOUT PEU adapter — advisory inference should be ALLOWED
        auto engine = create_inference_engine(registry.get(), nullptr);

        InferenceRequest request;
        request.request_id = "advisory-test-001";
        request.model_name = "llama-3-8b-q4_k_m";
        request.prompt = "Advisory inference (no Green Light needed)";
        request.max_tokens = 50;
        request.require_green_light = false; // Advisory only

        InferenceOptions options;
        options.require_green_light = false;

        auto response = engine->execute(request, options);
        if (!response.has_value()) {
            std::cout << "DEBUG: execute error: " << response.error() << std::endl;
        }
        assert(response.has_value()); // Must PASS - advisory inference doesn't require Green Light
        assert(response->model_name == "llama-3-8b-q4_k_m");

        std::cout << "[PASS] Advisory inference ALLOWED without PEU adapter (no Green Light required)" << std::endl;
    }

    std::cout << "\n=== All Native AI Model Provider Tests PASSED ===" << std::endl;
    return 0;
}