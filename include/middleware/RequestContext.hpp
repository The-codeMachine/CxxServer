#pragma once

#include <string>
#include <cstdint>
#include <unordered_map>
#include <optional>

/// <summary>
/// 
/// Stores the context of a specific request. It holds
/// things such as:
///  - User id
///  - Auto generated id (unique id)
///  - Locals (variables that can be added/removed from the request context)
/// 
/// It owns all of these, and generates its own unique id,
/// useful for logging which specific request did something,
/// say changing confidential information. Good for tracking. 
/// 
/// This is non-copyable but moveable. 
/// 
/// </summary>
class RequestContext {
public:
	RequestContext(uint64_t userId);

	RequestContext(const RequestContext&) = delete;
	RequestContext& operator=(const RequestContext&) = delete;

	RequestContext(RequestContext&& other) noexcept;
	RequestContext& operator=(RequestContext&& other) noexcept;

	/// <summary>
	/// 
	/// Gets the request id of this RequestContext. 
	/// 
	/// </summary>
	/// <returns>The request id</returns>
	[[nodiscard]] uint32_t id() const noexcept;

	/// <summary>
	/// 
	/// Gets the userId this RequestContext object
	/// references. 
	/// 
	/// </summary>
	/// <returns>The userId this request object relates to</returns>
	[[nodiscard]] uint64_t userId() const noexcept;

	/// <summary>
	/// 
	/// Gets a pointer from the local with the 
	/// correct id. Will not throw if it does not
	/// exist, will return std::nullopt.
	/// 
	/// </summary>
	/// <param name="id"></param>
	/// <returns>An optional pointer to the local variabke</returns>
	[[nodiscard]] std::optional<std::string*> local(const std::string& id) noexcept;

	/// <summary>
	/// 
	/// Gets a copy of the local with the correct
	/// id. Will return std::nullopt if it does 
	/// not exist. 
	/// 
	/// </summary>
	/// <param name="id"></param>
	/// <returns>A copy of the variable at id</returns>
	[[nodiscard]] std::optional<std::string> local(const std::string& id) const noexcept;
	
	/// <summary>
	/// 
	/// Inserts a value into locals, will silently
	/// fail if there is already a value at id. 
	/// 
	/// </summary>
	/// <param name="id"></param>
	/// <param name="value"></param>
	void insert(const std::string& id, const std::string& value) noexcept;

	/// <summary>
	/// 
	/// Completes a very basic test of RequestContext. 
	/// 
	/// </summary>
	static void testRequestContext();

private:
	/// <summary>
	/// 
	/// Generates the next valid request id. 
	/// 
	/// </summary>
	/// <returns>A valid request id for use</returns>
	static uint32_t _next_id();

private:
	uint32_t _id;
	uint64_t _user_id;

	std::unordered_map<std::string, std::string> _locals;

};