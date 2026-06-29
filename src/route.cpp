#include <Router.hpp>

#include <iostream>
#include <cassert>

Route::Route(HttpMethod method, const std::string& pattern, RouteHandler handler) :
	_method(method), _pattern(pattern), _handler(std::move(handler)),
	_segments(_split_path(_pattern)), _specificity(_calculate_specificity(_segments)) {
	if (!_handler)
		throw std::invalid_argument("A route handler is required");

	_validate_path();
}

bool Route::operator==(const Route& other) const {
	return _method == other._method &&
		_pattern == other._pattern &&
		_segments == other._segments &&
		_specificity == other._specificity;
}

bool Route::_is_parameter(std::string_view segment) noexcept {
	return segment.size() > 1 && segment.front() == ':';
}

std::string Route::_normalize_path(std::string path) {
	if (path.empty())
		return "/";

	if (path.front() != '/')
		throw std::invalid_argument("Route paths must begin with '/'");

	// treat "/path" and "/path/" as the same
	while (path.size() > 1 && path.back() == '/')
		path.pop_back();

	// reject "//"
	if (path.find("//") != std::string::npos)
		throw std::invalid_argument("Paths may not contain consecutive slashes");

	return path;
}

std::vector<std::string> Route::_split_path(std::string_view path) {
	std::vector<std::string> segments;

	if (path == "/")
		return segments;

	size_t start = 1;
	while (start < path.size()) {
		const size_t slash = path.find('/', start);

		if (slash == std::string_view::npos) {
			segments.emplace_back(path.substr(start));
			break;
		}

		segments.emplace_back(path.substr(start, slash - start));
		start = slash + 1;
	}

	return segments;
}

int Route::_calculate_specificity(const std::vector<std::string>& segments) noexcept {
	int score = 0;
	int weight = 1000000;

	for (const auto& segment : segments)
	{
		if (_is_parameter(segment))
		{
			score += weight;
		}
		else
		{
			score += weight * 2;
		}

		weight /= 10;
	}

	return score;
}

void Route::_validate_path() const {
	std::unordered_map<std::string, bool> parameterNames;

	for (const std::string& segment : _segments) {
		if (!_is_parameter(segment))
			continue;

		const std::string parameterName = segment.substr(1);

		if (parameterName.empty())
			throw std::invalid_argument("Route parameters must have a name");

		if (!parameterNames.emplace(parameterName, true).second) {
			throw std::invalid_argument("A route may not contain the same parameter twice");
		}
	}
}

HttpMethod Route::method() const noexcept {
	return _method;
}

const std::string& Route::pattern() const noexcept {
	return _pattern;
}

int Route::specificity() const noexcept {
	return _specificity;
}

RouteHandler Route::handler() const noexcept {
	return _handler;
}

bool Route::matches(const std::string& requestPath,
	std::unordered_map<std::string, std::string>& parameters) const {
	const std::string normalizedPath = _normalize_path(requestPath);
	const std::vector<std::string> requestSegments = _split_path(normalizedPath);

	if (requestSegments.size() != _segments.size())
		return false;

	std::unordered_map<std::string, std::string> extractedParameters;
	for (size_t i = 0; i < _segments.size(); ++i) {
		const std::string& patternSegment = _segments[i];
		const std::string& requestSegment = requestSegments[i];

		if (_is_parameter(patternSegment)) {
			const std::string parameterName = patternSegment.substr(1);

			if (requestSegment.empty())
				return false;

			extractedParameters.emplace(parameterName, requestSegment);
			continue;
		}

		if (patternSegment != requestSegment)
			return false;
	}

	parameters = std::move(extractedParameters);
	return true;
}

void Route::_execute(Context& context) const {
	_handler(context);
}

void Route::testRoute() {
	std::cout << "Route test\n";
	
	{
		std::cout << "Route Constructor test\n";

		Route route(HttpMethod::Get, "/user/:id", [](Context&) {});

		assert(route.method() == HttpMethod::Get);
		assert(route.pattern() == "/user/:id");

		std::cout << "Route Constructor test success\n";
	}

	{
		std::cout << "Route Matches test\n";

		Route route(HttpMethod::Get, "/user/:id/cool_student/:cool_variable", [](Context&) {});
		std::unordered_map<std::string, std::string> params;
		std::cout << "Route matches: " << route.matches("/user/2/cool_student/very_good_name", params) << "\n";

		std::cout << "Route param 1 (id): " << params["id"] << "\n";
		std::cout << "Route param 2 (cool_variable): " << params["cool_variable"] << "\n";

		params.clear();
		std::cout << "Route does not match: " << route.matches("/user/2/cool_student/45667/profile", params);

		std::cout << "Route Matches test success\n";
	}

	{
		std::cout << "Route Specificity test\n";

		Route r(HttpMethod::Get, "/user/:id/cool_student/:cool_variable", [](Context&) {});
		std::cout << "Route (\"/user/:id/cool_student/:cool_variable\") specificity: " << r.specificity() << "\n";
		assert(r.specificity() == 2121000);

		Route route(HttpMethod::Get, "/user/cool_student/:cool_variable/:id", [](Context&) {});
		std::cout << "Route (\"/user/cool_student/:cool_variable/:id\") specificity: " << route.specificity() << "\n";
		assert(route.specificity() == 2211000);

		std::cout << "Route Specificity test success\n";
	}

	std::cout << "Route test success\n";
}