#pragma once

#include "../relay/unix_relay.hpp"
#include "auth_flow.hpp"
#include <string>
#include <memory>

// ════════════════════════════════════════════════════════
// JUDGE BRIDGE — C++ ↔ Python LawGicArbiter
//
// This bridge:
//   1. Receives Undisputed + Flex tokens from C++ relay
//   2. Forwards to Python Judge via Unix socket
//   3. Receives ruling from Python Judge
//   4. Broadcasts ruling on C++ relay
//
// Python Judge stays as-is — pure logic, no C++
// C++ handles relay + mesh integration
// ═══════════════════════════════════════════════════════

namespace mesh {

class JudgeBridge {
public:
    JudgeBridge(
        UnixRelay& relay,
        const std::string& judge_sock_path  // /tmp/sovereign/judge_python.sock
    );

    // Forward tokens to Python Judge
    AuthJudgeRuling request_ruling(
        const std::string& session_id,
        const AuthUndisputedToken& undisputed,
        const AuthFlexToken& flex
    );

    // Check if Python Judge is alive
    bool judge_alive();

private:
    UnixRelay&  relay_;
    std::string judge_sock_path_;

    std::string send_to_python(const std::string& request);
    void log(const std::string& msg, const std::string& level = "INFO");
};

} // namespace mesh