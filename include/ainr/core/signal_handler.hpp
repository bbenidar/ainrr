// ─────────────────────────────────────────────────────────────────────────────
//  ainr/core/signal_handler.h - Async-signal-safe shutdown coordinator
// ─────────────────────────────────────────────────────────────────────────────


// ═══════════════════════════════════════════════════════════════════════════════
//            msg for those nurds who want to contrbute on this peace of sh**t
// ═══════════════════════════════════════════════════════════════════════════════
//
//     ALLOWED in a signal handler:
//      write(), _exit(), signal(), atomic stores to lock-free atomics.
//
//    FORBIDDEN:
//      malloc, free, new, delete, printf, fprintf, iostream, mutex lock,
//      condition_variable, any non-async-signal-safe function
//    reason:
//    our handler does ONE thing: a single relaxed atomic store
//    the main loop polls raised() and initiates shutdown from a safe context
//    where it's legal to lock mutexes, join threads, and free memory.
//  
//    why relaxed ordering ??:
//      we don't need happens-before with any other data


#pragma once

#include <atomic>
#include <signal.h> // ps: POSIX sigaction not in <csignal>

namespace ainr {
class SignalHandler {
    public:
    static void install() noexcept {
        struct sigaction sa{};
        sa.sa_handler = &handle;
        sa.sa_flags = SA_RESTART;
        sigemptyset(&sa.sa_mask);
        sigaction(SIGINT,  &sa, nullptr);
        sigaction(SIGTERM, &sa, nullptr);
    }

    private:
    static void handle(int /*sig*/) noexcept {
        flag_.store(true, std::memory_order_relaxed);
    }
    /// making it safe to use from a signal handler context.
    // NOLINTNEXTLINE(cppcoreguidelines-avoid-non-const-global-variables)
    static inline std::atomic<bool> flag_{false};

};

}