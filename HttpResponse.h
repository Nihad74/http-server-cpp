//
// Created by UDDIN on 26.11.2026.
//

#ifndef HTTP_SERVER_CPP_HTTPRESPONSE_H
#define HTTP_SERVER_CPP_HTTPRESPONSE_H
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
    int m_contentLength{};
    std::string m_reasonPhrase;
    StatusCode m_statusCode;

public:
    explicit HttpResponse(std::string_view responseMessage,
        std::string_view contentType,
        StatusCode statusCode);
    [[nodiscard]] std::string getResponseMessage() const {return m_responseMessage;}
    [[nodiscard]] std::string getContentType() const {return m_contentType;}
    [[nodiscard]] int getContentLength() const{return m_contentLength;}
    [[nodiscard]] std::string getReasonPhrase() const {return m_reasonPhrase;}
    [[nodiscard]] StatusCode getStatusCode() const {return m_statusCode;}

    static std::string buildResponseFromRequest(const std::optional<HttpRequest>& request) {
        if (!request.has_value()) {
            const HttpResponse response{"Bad request", "text/pain", StatusCode::BAD_REQUEST};
            return toString(response);
        }

        const std::string requestTarget{request->getTarget()};
        const HttpMethod requestMethod{request->getMethod()};

        if (requestTarget == "/" && requestMethod == HttpMethod::GET) {
            const HttpResponse response{"Hello, World!", "text/plain", StatusCode::OK};
            return toString(response);
        }
        if (requestTarget == "/about" && requestMethod == HttpMethod::GET) {
            const HttpResponse response{"About this server", "text/plain", StatusCode::OK};
            return toString(response);
        }

        if (requestTarget == "/health" && requestMethod == HttpMethod::GET) {
            const HttpResponse response{"OK", "text/plain", StatusCode::OK};
            return toString(response);
        }

        if (requestMethod == HttpMethod::GET) {
            const HttpResponse response{"Not Found", "text/plain", StatusCode::NOT_FOUND};
            return toString(response);
        }
        const HttpResponse response{"Method not allowed", "text/plain", StatusCode::METHOD_NOT_ALLOWED};
        return toString(response);
    }

    static std::string toString(const HttpResponse& response) {
        return "HTTP/1.1 " + toStatusCodeNumber(response.getStatusCode()) + " " + toResponsePhrase(response.getStatusCode()) + "\r\n"
        + "Content-Type:" + response.getContentType() + "\r\n"
        + "Content-Length:" + std::to_string(response.getContentLength()) +"\r\n"
        + "Connection:close\r\n"
        + "\r\n"
        + response.getResponseMessage();
    };

};
#endif //HTTP_SERVER_CPP_HTTPRESPONSE_H
