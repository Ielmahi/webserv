// =============================================================================
//  src/http/MimeTypes.cpp
//  OWNER: [ilelmahi]
//  PURPOSE: extension -> MIME type.  STUB.  Only the octet-stream fallback
//           is wired.  Fill the table below.
// =============================================================================

#include "MimeTypes.hpp"

std::string MimeTypes::fromPath(const std::string& path) {
	// TODO [ilelmahi]:
	//   1. Find the last '.' in `path`.  If none, or it's before the last
	//      '/', return "application/octet-stream".
	//   2. Lowercase the extension.
	//   3. Look it up in a static std::map<std::string,std::string>
	//      initialized once (local static inside this function works in C++98,
	//      though only via the classic "function returns reference to static"
	//      pattern since C++11's magic statics aren't guaranteed here).
	//
	// Minimum set to implement (pass the evaluator's tests):
	//   html, htm  -> text/html
	//   css        -> text/css
	//   js         -> application/javascript
	//   json       -> application/json
	//   txt        -> text/plain
	//   xml        -> application/xml
	//   png        -> image/png
	//   jpg, jpeg  -> image/jpeg
	//   gif        -> image/gif
	//   ico        -> image/x-icon
	//   svg        -> image/svg+xml
	//   pdf        -> application/pdf
	//   mp4        -> video/mp4
	//   webm       -> video/webm
	(void)path;
	return "application/octet-stream";
}
