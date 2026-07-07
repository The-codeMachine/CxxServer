#include <Route.hpp>

#include <cassert>
#include <iostream>

int main() {
	std::cout << "Route test\n";

	{
		std::cout << "Constructor test\n";

		Route route(HttpMethod::Get, "/user/:id", [](Context&) {});

		assert(route.method() == HttpMethod::Get);
		assert(route.pattern() == "/user/:id");

		std::cout << "Constructor test success\n";
	}

	{
		std::cout << "Matches test\n";

		Route route(HttpMethod::Get, "/user/:id/cool_student/:cool_variable", [](Context&) {});
		std::unordered_map<std::string, std::string> params;
		assert(route.matches("/user/2/cool_student/very_good_name", params));

		assert(params["id"] == "2");
		assert(params["cool_variable"] == "very_good_name");

		params.clear();
		assert(!route.matches("/user/2/cool_student/45667/profile", params));

		std::cout << "Matches test success\n";
	}

	{
		std::cout << "Specificity test\n";

		Route r(HttpMethod::Get, "/user/:id/cool_student/:cool_variable", [](Context&) {});
		assert(r.specificity() == 2121000);

		Route route(HttpMethod::Get, "/user/cool_student/:cool_variable/:id", [](Context&) {});
		assert(route.specificity() == 2211000);

		std::cout << "Specificity test success\n";
	}

	std::cout << "Route test success\n";

	return 0;
}