#ifndef ERROR_PAGES_HPP
#define ERROR_PAGES_HPP

#include "Common.hpp"

class ErrorPages {
public:

    static std::string messageFor(int code);

    static std::string defaultBody(int code);
};

#endif
