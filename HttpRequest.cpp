#include "HttpRequest.h"
//
// Created by UDDIN on 20.11.2026.
//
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
