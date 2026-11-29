//
// Created by UDDIN on 26.11.2026.
//

#ifndef HTTP_SERVER_CPP_HTTPRESPONSE_H
#define HTTP_SERVER_CPP_HTTPRESPONSE_H
#include <map>
#include <string>

#include "HttpRequest.h"

enum class StatusCode {
    OK = 200,
    BAD_REQUEST = 400,
    NOT_FOUND = 404,
    METHOD_NOT_ALLOWED = 405,
    INTERNAL_SERVER_ERROR = 500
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
    [[nodiscard]] size_t getContentLength() const{return m_responseMessage.size();}
    [[nodiscard]] std::string getReasonPhrase() const {return toResponsePhrase(m_statusCode);}
    [[nodiscard]] StatusCode getStatusCode() const {return m_statusCode;}
    [[nodiscard]] const std::multimap<std::string, std::string>& getHeaders() const {return m_headers;}

    static std::string toString(const HttpResponse& response) {
        std::string responseMessage{"HTTP/1.1 "};
        responseMessage.append(std::to_string(static_cast<int>(response.getStatusCode())));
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
        responseMessage.append("Connection:close");
        responseMessage.append("\r\n");
        responseMessage.append("\r\n");
        responseMessage.append(response.getResponseMessage());
        return responseMessage;
    };

    void addHeader(std::string_view key , std::string_view value);

};
#endif //HTTP_SERVER_CPP_HTTPRESPONSE_H
