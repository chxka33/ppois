#include "museum/audit_log_entry.hpp"

#include <sstream>
#include <utility>

namespace museum {

AuditLogEntry::AuditLogEntry(std::string timestamp, std::string actorName, std::string action, std::string details)
    : timestamp_(std::move(timestamp)),
      actorName_(std::move(actorName)),
      action_(std::move(action)),
      details_(std::move(details)) {}

bool AuditLogEntry::matchesActor(const std::string& actor) const {
    return actorName_ == actor;
}

std::string AuditLogEntry::formatEntry() const {
    std::ostringstream stream;
    stream << "[" << timestamp_ << "] " << actorName_ << ": " << action_ << " - " << details_;
    return stream.str();
}

bool AuditLogEntry::isSecurityRelated() const {
    return action_.find("ALARM") != std::string::npos ||
           action_.find("LOCKDOWN") != std::string::npos ||
           action_.find("ACCESS") != std::string::npos;
}

} // namespace museum
