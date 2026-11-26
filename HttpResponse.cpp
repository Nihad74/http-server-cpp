//
// Created by UDDIN on 26.11.2026.
//
#include "HttpResponse.h"

HttpResponse::HttpResponse(const std::string_view responseMessage, const std::string_view contentType, const StatusCode statusCode)
    : m_responseMessage{responseMessage}, m_contentType{contentType}, m_statusCode{statusCode} {
    m_contentLength = static_cast<int>(responseMessage.size());
    m_reasonPhrase = toResponsePhrase(statusCode);

}



