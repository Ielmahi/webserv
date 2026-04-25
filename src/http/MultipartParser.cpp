// =============================================================================
//  src/http/MultipartParser.cpp
//  OWNER: [ilelmahi]
// =============================================================================

#include "MultipartParser.hpp"

bool MultipartParser::parse(const std::vector<char>& body,
                            const std::string& boundary,
                            std::vector<MultipartPart>& out) {
    // TODO [ilelmahi]: RFC 7578.
    //   1. The wire boundary is "--" + boundary.
    //   2. The body is split into parts by "\r\n--<boundary>\r\n".
    //   3. The final part is terminated by "\r\n--<boundary>--\r\n".
    //   4. Each part = headers + "\r\n\r\n" + raw body.
    //      Common headers:
    //        Content-Disposition: form-data; name="<name>"; filename="<file>"
    //        Content-Type: image/png
    //   5. Extract `name`, `filename`, `content_type` into the MultipartPart.
    //   6. Empty filename means a regular text field, not a file.
    //
    //   Edge cases that bite people:
    //     - body may not have a trailing CRLF before the closing boundary
    //     - filename can contain spaces (quoted)
    //     - boundary can be at the very start (no leading CRLF)
    //
    //   Be CAREFUL: this is binary-safe. Use vector<char> + memmem-style
    //   scan, NOT std::string::find on the body (would stop at first NUL
    //   for some libstdc++ flags).
    (void)body; (void)boundary; (void)out;
    return false;
}

std::string MultipartParser::extractBoundary(const std::string& content_type_hdr) {
    // TODO [ilelmahi]:
    //   look for "boundary=" (case-insensitive) in `content_type_hdr`.
    //   value runs until ';' or end-of-string. strip surrounding quotes if any.
    //   return "" if absent.
    (void)content_type_hdr;
    return "";
}
