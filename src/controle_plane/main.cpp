// ═══════════════════════════════════════════════════════════════════════════════
//                bbenidar 10/02/26
// ═══════════════════════════════════════════════════════════════════════════════
//
//  ┌─────────────────────────────────────────────────────────────────────────┐
//  │                       MAIN.CPP                                          │
//  ├─────────────────────────────────────────────────────────────────────────┤
//  │  This is the entry point for the ainr AI-Native Runtime.                │
//  │  It demonstrates the Phase 1 capabilities: spawning mock AI agents      │
//  │  under a Supervisor that enforces token limits and wall-time limits.    │
//  │                                                                         │
//  │  In Phase 3, this will become a gRPC server that accepts agent          │
//  │  submission RPCs from remote clients.                                   │
//  └─────────────────────────────────────────────────────────────────────────┘
//═════════════════════════════════════════════════════════════════════════════════


// ---------------------
#include "include/ainr/core/signal_handler.hpp"
// --------------------
#include <array>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <thread>


int main() {
    using namespace ainr;

    // handle signal: SIGINT/SIGTERM
    SignalHandler::install();

}


