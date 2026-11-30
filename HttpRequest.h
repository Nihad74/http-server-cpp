//
// Created by UDDIN on 20.11.2026.
//

#ifndef HTTP_SERVER_CPP_HTTPREQUEST_H
#define HTTP_SERVER_CPP_HTTPREQUEST_H


#include <iostream>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

enum class HttpMethod {
    GET,
    POST,
    PUT,
    DELETE
};


class HttpRequest {
private:
    HttpMethod m_method{};
    std::string m_target{};
    std::string m_version{};
    std::multimap<std::string, std::string> m_headers{};
    HttpRequest(HttpMethod method, std::string_view target, std::string_view version);
    static std::optional<std::multimap<std::string, std::string>> extractAdditionalHeaders(std::string_view remainingHeader);
    static std::string_view trim(std::string_view sv);
    static std::string toLower(std::string_view sv);

public:

    [[nodiscard]] HttpMethod getMethod() const;
    [[nodiscard]] std::string_view getTarget() const;
    [[nodiscard]] std::string_view getVersion() const;
    [[nodiscard]] const std::multimap<std::string, std::string>& getHeaders() const {return m_headers;}
    void setHeaders(const std::multimap<std::string, std::string>& headers);
    [[nodiscard]] std::vector<std::string_view> getHeaderByKey(const std::string& key) const;

    static std::optional<HttpRequest> parseHttpRequest(std::string_view header) {
        const size_t pos{header.find("\r\n")};
        if (pos == std::string_view::npos) {
            std::cout << "HTTP Request could not be parsed.\n";
            return std::nullopt;
        }
        const std::string_view firstLine{header.substr(0, pos)};

        const size_t firstWhitespaceIndex{firstLine.find(' ')};
        if (firstWhitespaceIndex == std::string_view::npos) {
            return std::nullopt;
        }
        const size_t secondWhitespaceIndex{firstLine.find(' ', firstWhitespaceIndex+1)};
        if (secondWhitespaceIndex == std::string_view::npos) {
            return std::nullopt;
        }

        HttpMethod method;
        if (const std::string_view methodString{firstLine.substr(0, firstWhitespaceIndex) }; methodString == "GET") {
            method = HttpMethod::GET;
        } else if (methodString == "POST") {
            method = HttpMethod::POST;
        } else if (methodString == "PUT") {
            method = HttpMethod::PUT;
        } else if (methodString == "DELETE") {
            method = HttpMethod::DELETE;
        } else {
            std::cout << "Request Method could not be parsed.\n";
            return std::nullopt;
        }

        const std::string_view target{firstLine.substr(firstWhitespaceIndex+1, secondWhitespaceIndex-firstWhitespaceIndex-1)};
        if (target.empty()) {
            std::cout << "No target.\n";
            return std::nullopt;
        }

        const std::string_view version{firstLine.substr(secondWhitespaceIndex+1)};
        if (version != "HTTP/1.1") {
            std::cout << "Wrong version.\n";
            return std::nullopt;
        }

        //extract headers
        const std::string_view remainingHeader{header.substr(pos+2)};
        const std::optional<std::multimap<std::string, std::string>> additionalHeaders{extractAdditionalHeaders(remainingHeader)};
        HttpRequest request{method, target, version};
        if (!additionalHeaders.has_value()) {
            return std::nullopt;
        }
        request.setHeaders(additionalHeaders.value());
        return request;
    }

};


#endif //HTTP_SERVER_CPP_HTTPREQUEST_H