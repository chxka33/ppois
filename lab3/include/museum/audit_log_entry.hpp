#pragma once

#include <string>

namespace museum {

class AuditLogEntry {
public:
    AuditLogEntry() = default;
    AuditLogEntry(std::string timestamp, std::string actorName, std::string action, std::string details);

    const std::string& timestamp() const noexcept { return timestamp_; }
    const std::string& actorName() const noexcept { return actorName_; }
    const std::string& action() const noexcept { return action_; }
    const std::string& details() const noexcept { return details_; }

    bool matchesActor(const std::string& actor) const;
    std::string formatEntry() const;
    bool isSecurityRelated() const;

private:
    std::string timestamp_;
    std::string actorName_;
    std::string action_;
    std::string details_;
};

} // namespace museum
