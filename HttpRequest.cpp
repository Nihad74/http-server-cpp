//
// Created by UDDIN on 20.11.2026.
//
#include "HttpRequest.h"
#include <vector>

HttpRequest::HttpRequest(const HttpMethod method, const std::string_view target, const std::string_view version)
    : m_method{method}, m_target{target}, m_version{version}{
}

HttpMethod HttpRequest::getMethod() const {
    return m_method;
}

std::string_view HttpRequest::getTarget() const {
    return m_target;
}

std::string_view HttpRequest::getVersion() const {
    return m_version;
}

void HttpRequest::addHeader(std::string_view key, std::string_view value) {
    m_headers.emplace(key, value);
}

const auto &HttpRequest::getHeaderByKey(const std::string &key) const {
    const auto [first, last] = m_headers.equal_range(key);
    std::vector<std::string_view> results{};

    for (auto it = first; it != last; ++it) {
        results.emplace_back(it->second);
    }
    return results;
}
