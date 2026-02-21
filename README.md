# ainr — AI-Native Runtime: Architecture

## Overview

`ainr` is a high-performance, sandboxed, multi-agent AI runtime built in C++20.
It is infrastructure-level software — the goal is Docker/Kubernetes-tier reliability
for AI agent workloads

## Layer Map

```
┌─────────────────────────────────────────────────────┐
│  Control Plane  (CLI → gRPC in Phase 3)             │
├─────────────────────────────────────────────────────┤
│  Supervisor     (lifecycle, limits, observability)  │
├─────────────────────────────────────────────────────┤
│  Agent Runtime  (IAgent, resource accounting)       │
├─────────────────────────────────────────────────────┤
│  Inference Engine  (token loop, KV cache — Phase 2) │
├─────────────────────────────────────────────────────┤
│  Sandbox Layer  (namespaces, cgroups — Phase 2)     │
├─────────────────────────────────────────────────────┤
│  Core  (Logger, ThreadPool, RingBuffer, Signals)    │
└─────────────────────────────────────────────────────┘
```

---