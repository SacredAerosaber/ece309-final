// src/policy/policies.cpp — YOU IMPLEMENT. Spec §5.2.

#include "policy/policies.h"

#include <utility>

AllowlistPolicy::AllowlistPolicy(const std::vector<std::string>& programs)
    : programs_(programs.begin(), programs.end()) {}    // constructor

Decision AllowlistPolicy::evaluate(const CommandRequest& req) {
    if (programs_.count(req.program) > 0) { // program is in allowlist
        return Decision::allow("'" + req.program + "' is on the allowlist", name());
    }
    return Decision::deny("'" + req.program + "' is not on the allowlist", name()); // program is not in allowlist
}

ArgumentPatternPolicy::ArgumentPatternPolicy(std::vector<std::string> patterns)
    : patterns_(std::move(patterns)) {}

Decision ArgumentPatternPolicy::evaluate(const CommandRequest& req) {
    const std::string line = req.command_line();
    for (const std::string& p : patterns_) {
        if (p.empty()) {    // skip empty patterns
            continue;
        }
        if (line.find(p) != std::string::npos) {  // scan for disallowed patterns
            return Decision::deny("'" + req.program + "' contains disallowed pattern '" + p + "'", name());
        }
    }
    return Decision::allow("'" + req.program + "' contains no disallowed patterns", name());
}

ConfirmPolicy::ConfirmPolicy(const std::vector<std::string>& programs)
    : programs_(programs.begin(), programs.end()) {}    // constructor

Decision ConfirmPolicy::evaluate(const CommandRequest& req) {
    if (programs_.count(req.program) > 0) {    // is program in list
        return Decision::ask("'" + req.program + "' needs confirmation", name());
    }
    return Decision::allow("'" + req.program + "' does not need confirmation", name());
}

RateLimitPolicy::RateLimitPolicy(std::size_t max_commands, double window_seconds, const Clock& clock)
    : max_(max_commands), window_(window_seconds), clock_(clock) {}

Decision RateLimitPolicy::evaluate(const CommandRequest& req) {
    double now = clock_.now_seconds();
    while (!times_.empty() && now - times_.front() >= window_) {   // queue must not be empty, pop timestamps outside window one by one
        times_.pop();
    }
    if (times_.size() >= max_) {
        return Decision::deny("rate limit exceeded", name());   // too many timestamps in window, rate limit exceeded
    }
    times_.push(now);   // push current request
    (void) req;
    return Decision::allow("within rate limit", name());    // within rate limit
}

std::size_t RateLimitPolicy::tracked() const noexcept { return times_.size(); }
