//
// Created by Nihad Uddin on 26.11.26.
//

#ifndef HTTP_SERVER_CPP_REQUESTHANDLER_H
#define HTTP_SERVER_CPP_REQUESTHANDLER_H
#include <string>
#include "HttpRequest.h"
#include "HttpResponse.h"
#include <fstream>
class RequestHandler {
public:
    static std::string buildResponseFromRequest(const std::optional<HttpRequest>& request) {
        if (!request.has_value()) {
            const HttpResponse response{"Bad request", "text/plain", StatusCode::BAD_REQUEST};
            return HttpResponse::toString(response);
        }

        const std::string requestTarget{request->getTarget()};
        const HttpMethod requestMethod{request->getMethod()};

        if (requestTarget == "/" && requestMethod == HttpMethod::GET) {
            const HttpResponse response{"Hello, World!", "text/plain", StatusCode::OK};
            return HttpResponse::toString(response);
        }
        if (requestTarget == "/about" && requestMethod == HttpMethod::GET) {
            const HttpResponse response{"About this server", "text/plain", StatusCode::OK};
            return HttpResponse::toString(response);
        }

        if (requestTarget == "/health" && requestMethod == HttpMethod::GET) {
            const HttpResponse response{"OK", "text/plain", StatusCode::OK};
            return HttpResponse::toString(response);
        }

        if (requestTarget == "/index.html" && requestMethod == HttpMethod::GET) {
            std::ifstream file{"www/index.html", std::ios::binary};

            if (file) {
                std::string body{
                    std::istreambuf_iterator<char>{file},
                    std::istreambuf_iterator<char>{}
                };
                const HttpResponse response{body, "text/html;charset=utf-8", StatusCode::OK};
                return HttpResponse::toString(response);
            }
        }

        if (requestTarget == "/porsche.png" && requestMethod == HttpMethod::GET) {
            std::ifstream file{"www/porsche.png", std::ios::binary};

            if (file) {
                std::string body{
                    std::istreambuf_iterator<char>{file},
                    std::istreambuf_iterator<char>{}
                };

                const HttpResponse response{body, "image/png", StatusCode::OK};
                return HttpResponse::toString(response);
            }
        }

        if (requestMethod == HttpMethod::GET) {
            const HttpResponse response{"Not Found", "text/plain", StatusCode::NOT_FOUND};
            return HttpResponse::toString(response);
        }

        HttpResponse response{"Method not allowed", "text/plain", StatusCode::METHOD_NOT_ALLOWED};
        response.addHeader("Allow", "GET");
        return HttpResponse::toString(response);
    }
};
#endif //HTTP_SERVER_CPP_REQUESTHANDLER_H
