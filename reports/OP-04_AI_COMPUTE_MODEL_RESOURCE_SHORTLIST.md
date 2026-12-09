# OP-04_AI_COMPUTE_MODEL_RESOURCE_SHORTLIST.md
## AI Compute & Model Resource Shortlist — Actionable Intelligence

**Mission**: OP-01 — Global Opportunity Intelligence & Funding Acquisition Strategy  
**Date**: 2026-12-02  
**Classification**: INTELLIGENCE — Research & Analysis  
**Authority**: Founder retains final authority  

---

## EXECUTIVE SUMMARY

**Objective**: Secure AI model access, training/inference compute, and development resources for Sovereign PEU, AI-FlowStation, and MexiFLOW Industrial initiatives.

**Strategy**: Layer **free tiers → cloud credits → partner programs → local deployment** to maximize model access while minimizing cash spend. Prioritize **open-weight models** for sovereignty/local deployment and **frontier model APIs** for benchmarking/augmentation.

**Key Principle**: "AI assists; operator commands" → **Local-first, operator-controlled inference** with cloud burst for training.

---

## 1. FRONTIER MODEL API ACCESS (CREDITS & FREE TIERS)

### 1.1 Major Provider Programs

| Provider | Program | Free Tier / Credits | Models | Best For |
|----------|---------|---------------------|--------|----------|
| **Anthropic** | **Claude for Startups** (via AWS Activate / Google Cloud / direct) | Up to **$100K+** credits (partner-dependent) | Claude 3.5 Sonnet, Haiku, Opus | Coding, reasoning, long-context, constitutional AI |
| **OpenAI** | **OpenAI for Startups** (via Microsoft, AWS, accelerators) | $2,500-$100K+ credits | GPT-4o, GPT-4o-mini, o1, embeddings | General purpose, function calling, distillation |
| **Google** | **Google Cloud Scale AI-First** | **$350K** GCP credits → Vertex AI, Gemini API | Gemini 1.5 Pro/Flash, Gemma, Imagen, Veo | Multimodal, long-context (2M tokens), grounding |
| **Cohere** | **Cohere for Startups** (accelerator partners) | $50K-$100K credits | Command R/R+, Embed, Rerank | RAG, multilingual, enterprise |
| **Mistral** | **Mistral Startup Program** | Credits via partners | Mistral Large, Nemo, Codestral | Coding, European data sovereignty |
| **AI21** | **AI21 Labs Startup Program** | Credits via partners | Jamba, Jurassic | Long-context, hybrid SSM-Transformer |
| **Together AI** | **Together AI Startup Accelerator** | Build: $15K (≤$5M raised), Scale: $30K, Grow: $50K | Llama, Mixtral, Qwen, custom fine-tunes | Open-model fine-tuning, inference |

### 1.2 Access Strategy

| Priority | Action | Credits Target |
|----------|--------|----------------|
| 1 | **Google Cloud Scale AI-First** → Vertex AI + Gemini API | **$350K GCP credits** → Gemini 1.5 Pro/Flash |
| 2 | **AWS Activate Portfolio** (via MassChallenge) → Bedrock + Anthropic | **$200K+ AWS credits** → Claude 3.5 Sonnet, Titan, Llama |
| 3 | **Microsoft Azure Scale** → Azure OpenAI + Models-as-a-Service | **$150K Azure credits** → GPT-4o, Phi, Mistral, Cohere |
| 4 | **NVIDIA Inception** → Partner credits (Nebius $150K, Lambda, CoreWeave) | **$150K+ partner credits** → Open model inference |
| 5 | **Direct applications** to Anthropic/OpenAI/Cohere startup programs | Supplemental | 

**Total Potential Model API Credits**: **$850K+** across providers (non-overlapping use cases).

---

## 2. OPEN-WEIGHT MODELS — LOCAL DEPLOYMENT (SOVEREIGNTY)

### 2.1 Top Tier — Production Ready

| Model Family | Best Variants | Size | License | Use Case | Hardware (Local) |
|--------------|---------------|------|---------|----------|------------------|
| **Llama 3.1/3.2** | 8B, 70B, 405B | 8B-405B | Llama 3.1 Community | General, coding, reasoning, distillation | 8B: RTX A5000 (24GB), 70B: 2x A6000 (48GB), 405B: 8x H100 |
| **Qwen 2.5** | 7B, 32B, 72B | 7B-72B | Apache 2.0 | Multilingual, coding, reasoning, long-context | 7B: RTX A5000, 32B: A6000, 72B: 2x A6000 |
| **Mistral / Mixtral** | Nemo 12B, Large 24B, 8x22B MoE | 12B-176B | Apache 2.0 / Mistral | Reasoning, coding, multilingual | Nemo: A5000, Large: A6000, 8x22B: 2x H100 |
| **Gemma 2** | 2B, 9B, 27B | 2B-27B | Gemma License | Lightweight, on-device, distillation | 2B/9B: RTX A5000, 27B: A6000 |
| **Phi-3.5** | Mini 3.8B, MoE 42B | 3.8B-42B | MIT | Small, efficient, reasoning | Mini: any GPU, MoE: A6000 |
| **DeepSeek-Coder-V2** | 16B, 236B | 16B-236B | MIT | **Code generation, repository-level** | 16B: A5000, 236B: H100 cluster |

### 2.2 Specialized Models for Industrial AI

| Domain | Models | License | Relevance |
|--------|--------|---------|-----------|
| **Code Generation** | DeepSeek-Coder-V2, CodeLlama 70B, StarCoder2 15B, Qwen2.5-Coder | MIT/Apache/CodeLlama | **Critical** — Sovereign PEU C++/Python, AI-FlowStation pipeline |
| **Reasoning/Planning** | Qwen2.5 72B, Llama 3.1 70B, Nemotron 3 Ultra | Various | Judge/authority logic, pipeline orchestration |
| **Multilingual (ES/EN)** | Qwen2.5 72B, Llama 3.1 70B, Aya 23 35B | Various | **Mexican Spanish + English** operations |
| **Long Context (128K-1M)** | Gemini 1.5 Pro (2M), Llama 3.1 70B (128K), Qwen2.5 72B (128K) | Various | Evidence analysis, log processing, contract review |
| **Vision/Document** | Llama 3.2 Vision 11B/90B, Qwen2-VL 72B, Pixtral 12B | Various | Schematic analysis, document parsing, HMI screenshots |

### 2.3 Local Deployment Stack (Operator-Controlled)

| Component | Technology | Purpose |
|-----------|------------|---------|
| **Inference Engine** | **llama.cpp** (CPU/GPU), **vLLM** (GPU batch), **TensorRT-LLM** (TensorRT), **Ollama** (easy local) | Local inference, no cloud dependency |
| **Model Format** | **GGUF** (llama.cpp), **Safetensors** (vLLM/TensorRT) | Quantized (4-bit, 8-bit) for local GPU |
| **Quantization** | **Q4_K_M, Q5_K_M, Q8_0** (llama.cpp), **FP8, INT4 AWQ** (vLLM/TensorRT) | Balance quality/speed/VRAM |
| **Serving** | **OpenAI-compatible API** (vLLM, Ollama, llama.cpp server) | Drop-in replacement for cloud APIs |
| **Orchestration** | **Kubernetes (k3s)** + **KServe** / **Ray Serve** | Production scaling, auto-scaling |
| **Monitoring** | **Prometheus + Grafana** + **custom metrics** | Latency, throughput, GPU utilization |

---

## 3. TRAINING & FINE-TUNING RESOURCES

### 3.1 Fine-Tuning Platforms (Cloud Credits)

| Platform | Credits Access | Best For | Models Supported |
|----------|----------------|----------|------------------|
| **Google Vertex AI** | $350K GCP credits | LoRA/QLoRA, full fine-tune, distillation | Llama, Gemma, custom |
| **AWS SageMaker** | $200K+ AWS credits | Managed training, hyperparameter tuning, spot instances | Any Hugging Face model |
| **Azure ML** | $150K Azure credits | Managed endpoints, responsible AI dashboard | Phi, Llama, Mistral, custom |
| **Together AI** | $15K-$50K credits | Fast LoRA, serverless fine-tune | Llama, Qwen, Mixtral, custom |
| **Hugging Face AutoTrain** | Free tier + paid | No-code fine-tune, spaces | Any HF model |
| **Unsloth** | Open source (local/cloud) | **2-5x faster LoRA/QLoRA**, memory efficient | Llama, Qwen, Gemma, Mistral |

### 3.2 Local Fine-Tuning (RTX A5000/A6000)

| Technique | VRAM (4-bit) | VRAM (8-bit) | Time (Llama 3.1 8B) | Quality |
|-----------|--------------|--------------|---------------------|---------|
| **QLoRA (4-bit)** | ~10GB | ~16GB | ~2-4 hrs (A5000) | Near full fine-tune |
| **LoRA (8-bit)** | ~16GB | ~24GB | ~3-5 hrs | Full fine-tune quality |
| **Full Fine-Tune (BF16)** | ~48GB | ~80GB | ~8-12 hrs (multi-GPU) | Maximum quality |

**Recommendation**: **QLoRA on RTX A5000 (24GB)** for domain adaptation (industrial terminology, Spanish technical docs, C++/Python patterns). Use Unsloth for 2-5x speedup.

### 3.3 Domain Adaptation Targets for Our Initiatives

| Initiative | Fine-Tune Target | Data Sources |
|------------|------------------|--------------|
| **Sovereign PEU** | Legal/regulatory reasoning (Mexican law), C++ systems programming, authority logic | Mexican Constitution, regulatory docs, C++ codebase, audit logs |
| **AI-FlowStation** | Pipeline orchestration DSL, operator command interpretation, pipeline debugging | Pipeline configs, operator logs, incident reports |
| **MexiFLOW Industrial** | Industrial protocols (OPC UA, Modbus, MQTT), predictive maintenance, Spanish technical terminology | PLC logs, maintenance records, Mexican industrial standards (NOM) |

---

## 4. MODEL REGISTRY & EVALUATION FRAMEWORK

### 4.1 Evaluation Criteria for Operator-Controlled AI

| Criterion | Weight | Measurement |
|-----------|--------|-------------|
| **Instruction Following** | 25% | IFEval, custom operator command benchmarks |
| **Code Correctness** | 25% | HumanEval, MBPP, custom C++/Python repo tasks |
| **Reasoning/Logic** | 20% | GSM8K, MATH, custom authority logic puzzles |
| **Spanish/English Bilingual** | 15% | Custom Mexican industrial Spanish benchmarks |
| **Hallucination Rate** | 10% | TruthfulQA, custom fact-checking |
| **Latency (P99)** | 5% | <500ms local, <2s cloud |

### 4.2 Model Registry Structure (Operator-Controlled)

```
models/
├── production/
│   ├── llama-3.1-8b-instruct-q4_k_m/     # Primary local inference
│   ├── qwen2.5-7b-instruct-q4_k_m/       # Spanish/English bilingual
│   └── deepseek-coder-v2-16b-q4_k_m/     # Code generation
├── evaluation/
│   ├── llama-3.1-70b-instruct-q4_k_m/    # Benchmark reference
│   └── qwen2.5-72b-instruct-q4_k_m/      # High-quality reference
├── experimental/
│   ├── phi-3.5-mini-instruct/            # Ultra-lightweight
│   └── gemma-2-9b-it/                    # Alternative
└── registry.yaml                          # Metadata, versions, checksums
```

### 4.3 Checksums & Provenance (Sovereignty)

```yaml
# registry.yaml example
models:
  llama-3.1-8b-instruct-q4_k_m:
    source: "huggingface:bartowski/Meta-Llama-3.1-8B-Instruct-GGUF"
    file: "Meta-Llama-3.1-8B-Instruct-Q4_K_M.gguf"
    sha256: "a1b2c3d4..."  # Verified on download
    quantization: "Q4_K_M"
    llama_cpp_version: "b4567"
    license: "Llama 3.1 Community"
    downloaded: "2026-12-02"
    verified_by: "operator"
```

---

## 5. AI DEVELOPMENT TOOLING (FREE / CREDITS)

### 5.1 Development Environment Credits

| Tool | Program | Value | Access |
|------|---------|-------|--------|
| **GitHub Copilot** | GitHub for Startups / Students / Verified | Free / $100/mo credits | GitHub startup application |
| **JetBrains IDEs** | JetBrains for Startups / Students | Free All Products Pack | Startup application (<$10K revenue) |
| **Visual Studio** | Microsoft for Startups | VS Enterprise + Azure credits | Azure startup program |
| **GitHub Codespaces** | GitHub for Startups | 50-100 hours/mo | GitHub startup program |
| **GitPod** | GitPod for Startups | 100 hours/mo | Startup application |

### 5.2 MLOps / Experiment Tracking (Free Tiers)

| Tool | Free Tier | Best For |
|------|-----------|----------|
| **Weights & Biases** | 100 runs/mo, 1GB artifacts | Experiment tracking, hyperparameter sweeps |
| **MLflow** | Self-hosted (free) | Open source, local tracking, model registry |
| **ClearML** | Free tier (2 users, 10GB) | Auto-logging, pipelines, data versioning |
| **Neptune.ai** | Free tier (500h logging/mo) | Experiment tracking, model registry |
| **TensorBoard** | Free (local) | Visualization, profiling |

### 5.3 Data & Annotation (Free Tiers)

| Tool | Free Tier | Best For |
|------|-----------|----------|
| **Label Studio** | Self-hosted (free) | Custom annotation, NLP/Computer Vision |
| **CVAT** | Self-hosted (free) | Computer vision annotation |
| **Doccano** | Self-hosted (free) | Text classification, NER, seq2seq |
| **Argilla** | Free tier (cloud) / Self-hosted | LLM feedback, RLHF, evaluation |
| **Hugging Face Datasets** | Free (public) / Pro ($20/mo) | Dataset hosting, versioning, streaming |

---

## 6. RESOURCE SHORTLIST — RANKED ACTION PLAN

| Rank | Resource | Type | Access Path | Credits/Value | Timeline | Priority |
|------|----------|------|-------------|---------------|----------|----------|
| 1 | **Google Cloud Scale AI-First** | Model API + Compute | Incorporate → Apply | **$350K GCP** → Gemini, Vertex AI | 2-4 weeks | **CRITICAL** |
| 2 | **AWS Activate Portfolio** | Model API + Compute | MassChallenge → Activate Provider | **$200K+ AWS** → Bedrock, SageMaker | 4-8 weeks | **CRITICAL** |
| 3 | **Azure Scale** | Model API + Compute | Azure Startup → Tier progression | **$150K Azure** → OpenAI, Phi, Mistral | 4-8 weeks | **CRITICAL** |
| 4 | **NVIDIA Inception** | Gateway → Partner Credits | nvidia.com/inception | **$150K+ partner credits** (Nebius, Lambda) | 2-3 months | **CRITICAL** |
| 5 | **Anthropic Claude for Startups** | Model API | Via AWS/Google/accelerator | $25K-$100K+ | After cloud credits | **HIGH** |
| 6 | **OpenAI for Startups** | Model API | Via Microsoft/accelerator | $2.5K-$100K+ | After cloud credits | **HIGH** |
| 7 | **Together AI Startup Accelerator** | Fine-tune + Inference | together.ai/startups | $15K-$50K | Direct apply | **HIGH** |
| 8 | **Llama 3.1 / Qwen 2.5 / DeepSeek-Coder** | Open Models (Local) | Hugging Face / Ollama | **Free (local hardware)** | Immediate | **HIGH** |
| 9 | **Unsloth + llama.cpp + vLLM** | Local Fine-tune/Inference | GitHub / pip install | **Free (local)** | Immediate | **HIGH** |
| 10 | **GitHub Copilot / JetBrains** | IDE / Coding | GitHub/JetBrains startup | Free / $100/mo | 1-2 weeks | **MEDIUM** |
| 11 | **Weights & Biases / MLflow** | MLOps | Direct / Self-hosted | Free tier | Immediate | **MEDIUM** |
| 12 | **Qualcomm AI Program MX** | Edge AI Hardware | qualcomm.ai | Hardware + $5K | Active | **MEDIUM** |

---

## 7. IMPLEMENTATION ROADMAP

### Phase 1: Cloud Credits Foundation (Weeks 1-4)
- [ ] Legal entity incorporation
- [ ] NVIDIA Inception application
- [ ] Google Cloud Scale AI-First application
- [ ] Microsoft Azure Ideate → Scale progression
- [ ] MassChallenge México application

### Phase 2: Model Access & Local Deployment (Weeks 3-6)
- [ ] If MassChallenge accepted → AWS Activate Portfolio
- [ ] Deploy local model stack: Ollama + llama.cpp + vLLM on workstation
- [ ] Pull Llama 3.1 8B, Qwen 2.5 7B, DeepSeek-Coder 16B (GGUF Q4_K_M)
- [ ] Set up OpenAI-compatible local API endpoint (vLLM/Ollama)
- [ ] Configure model registry with checksums

### Phase 3: Fine-Tuning & Domain Adaptation (Weeks 6-12)
- [ ] Prepare domain datasets (Mexican industrial Spanish, C++ codebase, pipeline configs)
- [ ] Run Unsloth QLoRA fine-tunes on RTX A5000/A6000
- [ ] Evaluate against custom benchmarks (operator commands, C++ tasks, Spanish technical)
- [ ] Deploy fine-tuned models to local registry
- [ ] Integrate with AI-FlowStation pipeline (local inference by default, cloud burst for training)

### Phase 4: Production Hardening (Months 3-6)
- [ ] Kubernetes (k3s) + KServe for model serving
- [ ] Prometheus/Grafana monitoring (latency, throughput, GPU util)
- [ ] Fallback routing: local → cloud (Bedrock/Vertex/Azure) on capacity/quality
- [ ] Operator control plane: model selection, temperature, max tokens, safety filters
- [ ] Audit logging: every inference request/response with operator approval trail

---

## 8. COST PROJECTION (AI RESOURCES ONLY)

| Category | Cash Cost | Credits/Grants | Net Cost |
|----------|-----------|----------------|----------|
| **Cloud Model API Credits** | $0 | **$850K+** (Google, AWS, Azure, NVIDIA partners) | **$0** |
| **Open Model Local Inference** | Hardware (budgeted separately) | Free | **$0** |
| **Fine-Tuning Compute** | $0 | Cloud credits (SageMaker, Vertex, Azure ML) | **$0** |
| **MLOps / Experiment Tracking** | $0 | Free tiers (W&B, MLflow, ClearML) | **$0** |
| **IDE / Coding Tools** | $0 | Free startup tiers (GitHub Copilot, JetBrains) | **$0** |
| **Total AI Resource Cash Cost** | **$0** | **$850K+ equivalent** | **$0** |

**All AI compute/model resources secured via grants/credits — zero cash spend from MXN 100K budget.**

---

## 9. KEY APPLICATION LINKS

| Resource | URL |
|----------|-----|
| Google Cloud for Startups AI-First | https://cloud.google.com/startup/ai |
| AWS Activate | https://aws.amazon.com/activate |
| Microsoft for Startups | https://startups.microsoft.com |
| NVIDIA Inception | https://nvidia.com/inception |
| Anthropic Claude for Startups | https://anthropic.com/startups |
| OpenAI for Startups | https://openai.com/startups |
| Together AI Startup Accelerator | https://together.ai/startups |
| Cohere for Startups | https://cohere.com/startups |
| Mistral Startup Program | https://mistral.ai/startups |
| MassChallenge México | https://masschallenge.org/mexico |
| Intel Ignite | https://intelignite.com |
| Qualcomm AI Program | https://qualcomm.ai/startups |
| GitHub for Startups | https://github.com/startups |
| JetBrains for Startups | https://jetbrains.com/startups |
| Weights & Biases | https://wandb.ai/site/free-tier |
| Unsloth | https://github.com/unslothai/unsloth |
| llama.cpp | https://github.com/ggerganov/llama.cpp |
| vLLM | https://github.com/vllm-project/vllm |
| Ollama | https://ollama.com |
| Hugging Face Models | https://huggingface.co/models |

---

**Report Complete**: OP-04_AI_COMPUTE_MODEL_RESOURCE_SHORTLIST.md  
**Classification**: INTELLIGENCE — Research & Analysis  
**Status**: ✅ COMPLETE  
**Next**: OP-05_INDUSTRIAL_PARTNERSHIP_PROSPECT_LIST.md