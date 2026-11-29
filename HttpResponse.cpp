//
// Created by UDDIN on 26.11.2026.
//
#include "HttpResponse.h"

HttpResponse::HttpResponse(const std::string_view responseMessage, const std::string_view contentType, const StatusCode statusCode)
    : m_responseMessage{responseMessage}, m_contentType{contentType}, m_statusCode{statusCode} {

}

void HttpResponse::addHeader(std::string_view key, std::string_view value) {
        m_headers.emplace(key, value);
}


