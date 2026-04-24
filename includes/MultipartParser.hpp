// =============================================================================
//  includes/MultipartParser.hpp
//  OWNER: [ilelmahi]
//  PURPOSE: decode multipart/form-data bodies.  Only needed for POST uploads
//           from HTML <form enctype="multipart/form-data">.  The caller
//           already has Request::body (possibly post-chunked-decode) and the
//           boundary string extracted from Content-Type.
// =============================================================================

#ifndef MULTIPART_PARSER_HPP
#define MULTIPART_PARSER_HPP

#include "Common.hpp"

// One part of a multipart body.
struct MultipartPart {
	std::map<std::string, std::string>  headers;   // keys lowercased
	std::string                         filename;  // extracted from Content-Disposition, may be ""
	std::string                         name;      // form-field name, may be ""
	std::vector<char>                   data;
};

class MultipartParser {
public:
	// Given a full multipart body + its boundary, returns every part.
	// Throws std::runtime_error on malformed input (caller turns that into 400).
	//
	// [ilelmahi] TODO: implement boundary framing per RFC 7578:
	//   --boundary\r\n  <headers>\r\n\r\n  <data>  \r\n
	//   ... repeat ...
	//   --boundary--\r\n
	static std::vector<MultipartPart> parse(const std::vector<char>& body,
	                                        const std::string& boundary);

	// Extract the "boundary=" token from a Content-Type header like
	// `multipart/form-data; boundary=----WebKitFormBoundary...`.
	// Returns "" if absent.
	static std::string extractBoundary(const std::string& content_type);
};

#endif // MULTIPART_PARSER_HPP
