//
// Created by UDDIN on 26.11.2026.
//

#ifndef HTTP_SERVER_CPP_HTTPRESPONSE_H
#define HTTP_SERVER_CPP_HTTPRESPONSE_H
#include <map>
#include <string>

#include "HttpRequest.h"

enum class StatusCode {
    OK,
    BAD_REQUEST,
    NOT_FOUND,
    METHOD_NOT_ALLOWED,
    INTERNAL_SERVER_ERROR
};

inline std::string toResponsePhrase(const StatusCode statusCode) {
    switch (statusCode) {
        case StatusCode::OK:
            return "OK";
        case StatusCode::BAD_REQUEST:
            return "BAD REQUEST";
        case StatusCode::NOT_FOUND:
            return "NOT FOUND";
        case StatusCode::METHOD_NOT_ALLOWED:
            return "METHOD NOT ALLOWED";
        case StatusCode::INTERNAL_SERVER_ERROR:
            return "INTERNAL SERVER ERROR";
        default:
            return "status code is not parseable";
    }
}

inline std::string toStatusCodeNumber(StatusCode statusCode) {
    switch (statusCode) {
        case StatusCode::OK:
            return "200";
        case StatusCode::BAD_REQUEST:
            return "400";
        case StatusCode::NOT_FOUND:
            return "404";
        case StatusCode::METHOD_NOT_ALLOWED:
            return "405";
        case StatusCode::INTERNAL_SERVER_ERROR:
            return "500";
        default:
            return "-1";
    }

}

class HttpResponse {
private:
    std::string m_responseMessage;
    std::string m_contentType;
    std::multimap<std::string, std::string> m_headers{};
    StatusCode m_statusCode;


public:
    explicit HttpResponse(std::string_view responseMessage,
        std::string_view contentType,
        StatusCode statusCode);
    [[nodiscard]] std::string_view getResponseMessage() const {return m_responseMessage;}
    [[nodiscard]] std::string_view getContentType() const {return m_contentType;}
    [[nodiscard]] int getContentLength() const{return static_cast<int>(m_responseMessage.size());}
    [[nodiscard]] std::string getReasonPhrase() const {return toResponsePhrase(m_statusCode);}
    [[nodiscard]] StatusCode getStatusCode() const {return m_statusCode;}
    [[nodiscard]] std::multimap<std::string, std::string> getHeaders() const {return m_headers;}

    static std::string toString(const HttpResponse& response) {
        std::string responseMessage{"HTTP/1.1 "};
        responseMessage.append(toStatusCodeNumber(response.getStatusCode()));
        responseMessage.append(" ");
        responseMessage.append(toResponsePhrase(response.getStatusCode()));
        responseMessage.append("\r\n");
        responseMessage.append("Content-Type:");
        responseMessage.append(response.getContentType());
        responseMessage.append("\r\n");
        for (const auto& [name, value] : response.getHeaders()) {
            responseMessage.append(name);
            responseMessage.append(": ");
            responseMessage.append(value);
            responseMessage.append("\r\n");
        }
        responseMessage.append("Content-Length:");
        responseMessage.append(std::to_string(response.getContentLength()));
        responseMessage.append("\r\n");
        responseMessage.append("\r\n");
        responseMessage.append(response.getResponseMessage());
        return responseMessage;
    };

    void addHeader(std::string_view key , std::string_view value);

};
#endif //HTTP_SERVER_CPP_HTTPRESPONSE_H
