#ifndef AUDITLOG_H
#define AUDITLOG_H
#include <string>
#include <stdexcept>

namespace AuditLogger {
    void log_eviction(const std::string& key);
}

#endif
