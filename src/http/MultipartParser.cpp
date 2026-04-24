// =============================================================================
//  src/http/MultipartParser.cpp
//  OWNER: [ilelmahi]
//  PURPOSE: multipart/form-data decoder.  STUB.
// =============================================================================

#include "MultipartParser.hpp"

#include <stdexcept>

std::string MultipartParser::extractBoundary(const std::string& content_type) {
	// TODO [ilelmahi]:
	//   Scan for "boundary=" (case-insensitive).  The value may be quoted.
	//   Return the raw boundary string (without the leading "--").
	//   Example: `multipart/form-data; boundary=----abc123`  ->  "----abc123"
	(void)content_type;
	return "";
}

std::vector<MultipartPart> MultipartParser::parse(const std::vector<char>& body,
                                                  const std::string& boundary) {
	(void)body;
	(void)boundary;
	// TODO [ilelmahi]: RFC 7578 framing.
	//   delim      = "--" + boundary
	//   end-delim  = "--" + boundary + "--"
	//   Between delim and end-delim: headers block + \r\n\r\n + data + \r\n.
	//   For each part:
	//     - parse headers
	//     - from Content-Disposition extract name="..." and filename="..."
	//     - copy the data slice verbatim into MultipartPart::data
	//   Throw std::runtime_error on malformed input; caller turns that into 400.
	throw std::runtime_error("MultipartParser::parse: not implemented");
}
