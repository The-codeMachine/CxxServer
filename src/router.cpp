#include <Router.hpp>

Route::Route(HttpMethod method, const std::string& pattern, RouteHandler handler) :
	_method(method), _pattern(pattern), _handler(std::move(handler)) {
}

HttpMethod Route::method() const noexcept {
	return _method;
}

const std::string& Route::pattern() const noexcept {
	return _pattern;
}

bool Route::matches(const std::string& requestPath, 
	std::unordered_map<std::string, std::string>& parameters) const {

}

void Route::execute(Context& context) const {
	_handler(context);
}