// =============================================================================
//  includes/MimeTypes.hpp
//  OWNER: [ilelmahi]
//  PURPOSE: map a filesystem path (by extension) to a MIME type string.
//           Used by oachbani's StaticHandler before building Content-Type.
// =============================================================================

#ifndef MIME_TYPES_HPP
#define MIME_TYPES_HPP

#include "Common.hpp"

class MimeTypes {
public:
	// Looks at the suffix after the last '.' in `path`.
	// Falls back to "application/octet-stream" on unknown / missing extension.
	//
	// [ilelmahi] TODO: fill in at least these:
	//   html/htm -> text/html
	//   css      -> text/css
	//   js       -> application/javascript
	//   png/jpg/jpeg/gif/ico/svg
	//   txt/json/xml/pdf
	//   mp4/webm
	static std::string fromPath(const std::string& path);
};

#endif // MIME_TYPES_HPP
