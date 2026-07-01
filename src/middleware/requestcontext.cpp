#include <middleware/RequestContext.hpp>

#include <iostream>
#include <atomic>
#include <stdexcept>

RequestContext::RequestContext(uint64_t userId) : 
	_id(_next_id()), _user_id(userId) {}

RequestContext::RequestContext(RequestContext&& other) noexcept {
	_id = other._id;
	_user_id = other._user_id;
	_locals = other._locals;
}

RequestContext& RequestContext::operator=(RequestContext&& other) noexcept {
	_id = other._id;
	_user_id = other._user_id;
	_locals = other._locals;

	return *this;
}

uint32_t RequestContext::_next_id() {
	static std::atomic<uint32_t> nextId = 1;
	return nextId.fetch_add(1, std::memory_order_relaxed);
}

[[nodiscard]] uint32_t RequestContext::id() const noexcept {
	return _id;
}

[[nodiscard]] uint64_t RequestContext::userId() const noexcept {
	return _user_id;
}

[[nodiscard]] std::optional<std::string*> RequestContext::local(const std::string& id) noexcept {
	auto it = _locals.find(id);
	if (it == _locals.end())
		return std::nullopt;

	return &it->second;
}

[[nodiscard]] std::optional<std::string> RequestContext::local(const std::string& id) const noexcept {
	auto it = _locals.find(id);
	if (it == _locals.end())
		return std::nullopt;

	return it->second;
}

void RequestContext::insert(const std::string& id, const std::string& value) noexcept {
	auto it = _locals.find(id);
	if (it != _locals.end())
		return;

	_locals[id] = value;
}

void RequestContext::testRequestContext() {
	std::cout << "Request Context test\n";

	RequestContext req(24);
	std::cout << "Id: " << req.id() << ", UserId: " << req.userId() << "\n";

	req.insert("very_cool_variable", "very_interestingValue");
	std::optional<std::string*> reference = req.local("very_cool_variable");

	if (!reference.has_value())
		return;

	std::cout << "very_cool_variable: " << *reference.value() << "\n";
	*reference.value() = "this is so cool, it is almost like my beautiful technically not girlfriend";
	std::cout << "very_cool_variable: " << *reference.value() << "\n";

	std::cout << "Request Context test success\n";
}