//
// Created by UDDIN on 20.11.2026.
//
#include "HttpRequest.h"
#include <algorithm>
#include <vector>
#include <cctype>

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

void HttpRequest::setHeaders(const std::multimap<std::string, std::string> &headers) {
    m_headers = headers;
}

std::vector<std::string_view> HttpRequest::getHeaderByKey(const std::string &key) const {
    const auto [first, last] = m_headers.equal_range(toLower(key));
    std::vector<std::string_view> results{};

    for (auto it = first; it != last; ++it) {
        results.emplace_back(it->second);
    }
    return results;
}

std::optional<std::multimap<std::string, std::string> > HttpRequest::extractAdditionalHeaders(std::string_view remainingHeader) {
    std::multimap<std::string, std::string> headers{};
    bool foundHeaderEnd{false};
    while (!remainingHeader.empty()) {
        const auto lineEnd = remainingHeader.find("\r\n");
        if (lineEnd == std::string_view::npos) {
            return std::nullopt;
        }
        const auto line = remainingHeader.substr(0, lineEnd);
        if (line.empty()) {
            foundHeaderEnd = true;
            break;
        }
        const auto delimiterPos{line.find(':')};
        if (delimiterPos == std::string_view::npos) {
            std::cout << "Header format wrong\n";
            return std::nullopt;
        }
        const auto key = toLower(line.substr(0, delimiterPos));
        if (key.empty() || key.find_first_of(" \t") != std::string::npos) {
            return std::nullopt;
        }
        auto value = trim(line.substr(delimiterPos+1));
        headers.emplace(key, value);
        remainingHeader.remove_prefix(lineEnd +2);
    }
    if (!foundHeaderEnd) {
        return std::nullopt;
    }
    return headers;
}

std::string_view HttpRequest::trim(std::string_view sv) {
    while (!sv.empty() && ( sv.front() == ' ' || sv.front() == '\t')) sv.remove_prefix(1);
    while (!sv.empty() && (sv.back() == ' ' || sv.back() =='\t')) sv.remove_suffix(1);
    return sv;
}

std::string HttpRequest::toLower(std::string_view sv) {
    std::string result{sv};
    std::ranges::transform(result, result.begin(),
                           [](const unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return result;
}