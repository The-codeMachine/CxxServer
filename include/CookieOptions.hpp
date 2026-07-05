#pragma once

#include <Session.hpp>

#include <chrono>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

enum class SameSite {
    Strict,
    Lax,
    None
};

/// <summary>
/// 
/// A framework-owned value type. It describes how
/// a cookie is sent to the browser. It keeps the
/// cookie construction out of route handlers and
/// gives one secure, consistent place to enforce
/// defaults. Operations include:
///  - Construction
///  - Getting (path, name, value, domain, etc.)
///  - Setting (path, name, value, domain, etc.)
/// 
/// All variables include:
///  - Path
///  - Name
///  - Value
///  - Domain
///  - Secure
///  - Same Site policy
///  - Expiration date
///  - Max age
///  - Http only
/// 
/// Default constructor sets secure = true,
/// http only = true, and same site = LAX.
/// 
/// </summary>
class CookieOptions {
public:
    CookieOptions(std::string name, std::string value)
        : _name(std::move(name)),
        _value(std::move(value)) {

        _secure = true;
        _http_only = true;
        _same_site = SameSite::Lax;
    }

    /// <summary>
    /// 
    /// Gets the name of the cookie. 
    /// 
    /// </summary>
    /// <returns>The name of the cookie</returns>
    [[nodiscard]] const std::string& name() const noexcept {
        return _name;
    }

    /// <summary>
    /// 
    /// Gets the value of the cookie. 
    /// 
    /// </summary>
    /// <returns>The value of the cookie. </returns>
    [[nodiscard]] const std::string& value() const noexcept {
        return _value;
    }

    /// <summary>
    /// 
    /// Gets the path of the cookie. 
    /// 
    /// </summary>
    /// <returns>The path of the cookie</returns>
    [[nodiscard]] std::string_view path() const noexcept {
        return _path;
    }

    /// <summary>
    ///  
    /// Gets the domain of the cookie. 
    /// 
    /// </summary>
    /// <returns>The domain of the cookie</returns>
    [[nodiscard]] std::string_view domain() const noexcept {
        return _domain;
    }

    /// <summary>
    /// 
    /// Gets if the cookie is secure or not. 
    /// 
    /// </summary>
    /// <returns>The security of the cookie</returns>
    [[nodiscard]] bool secure() const noexcept {
        return _secure;
    }

    /// <summary>
    /// 
    /// Gets whether the cookie is http only or not. 
    /// 
    /// </summary>
    /// <returns>Whether the cookie is http only or not</returns>
    [[nodiscard]] bool httpOnly() const noexcept {
        return _http_only;
    }

    /// <summary>
    ///  
    /// Checks the same site policy of the cookie. 
    /// 
    /// </summary>
    /// <returns>The same site policy of the cookie</returns>
    [[nodiscard]] SameSite sameSite() const noexcept {
        return _same_site;
    }

    /// <summary>
    /// 
    /// Gets the expiration date of the cookie. 
    /// 
    /// </summary>
    /// <returns>The expiration date of the cookie</returns>
    [[nodiscard]] const std::optional<Auth::TimePoint>& expiresAt() const noexcept {
        return _expires_at;
    }

    /// <summary>
    /// 
    /// Gets the maxAge of the cookie. 
    /// 
    /// </summary>
    /// <returns>The max age of the cookie</returns>
    [[nodiscard]] const std::optional<std::chrono::seconds>& maxAge() const noexcept {
        return _max_age;
    }

    /// <summary>
    ///  
    /// Sets the cookie's path.
    /// 
    /// </summary>
    /// <param name="path"></param>
    /// <returns>A reference to the object changed</returns>
    CookieOptions& setPath(std::string path) {
        _path = std::move(path);
        return *this;
    }

    /// <summary>
    /// 
    /// Sets the cookie's domain. 
    /// 
    /// </summary>
    /// <param name="domain"></param>
    /// <returns>A reference to the object changed</returns>
    CookieOptions& setDomain(std::string domain) {
        _domain = std::move(domain);
        return *this;
    }

    /// <summary>
    /// 
    /// Sets the cookie to be secure or not. 
    /// 
    /// </summary>
    /// <param name="secure"></param>
    /// <returns>A reference to the object changed</returns>
    CookieOptions& setSecure(bool secure = true) noexcept {
        _secure = secure;
        return *this;
    }

    /// <summary>
    /// 
    /// Sets if the cookie is http only. 
    /// 
    /// </summary>
    /// <param name="httpOnly"></param>
    /// <returns>A reference to the object changed</returns>
    CookieOptions& setHttpOnly(bool httpOnly = true) noexcept {
        _http_only = httpOnly;
        return *this;
    }

    /// <summary>
    ///  
    /// Sets the cookies same site. 
    /// 
    /// </summary>
    /// <param name="sameSite"></param>
    /// <returns>A reference to the object changed</returns>
    CookieOptions& setSameSite(SameSite sameSite) noexcept {
        _same_site = sameSite;
        return *this;
    }

    /// <summary>
    /// 
    /// Sets the cookie's expiration date. 
    /// 
    /// </summary>
    /// <param name="expiresAt"></param>
    /// <returns>A reference to the object changed</returns>
    CookieOptions& setExpiresAt(Auth::TimePoint expiresAt) noexcept {
        _expires_at = expiresAt;
        return *this;
    }

    /// <summary>
    /// 
    /// Sets the max age of the cookie. 
    /// 
    /// </summary>
    /// <param name="maxAge"></param>
    /// <returns>A reference to a cookie option with a max age</returns>
    CookieOptions& setMaxAge(std::chrono::seconds maxAge) noexcept {
        _max_age = maxAge;
        return *this;
    }

private:
    std::string _name;
    std::string _value;

    std::string _path = "/";
    std::string _domain;

    bool _secure = true;
    bool _http_only = true;
    SameSite _same_site = SameSite::Lax;

    std::optional<std::chrono::system_clock::time_point> _expires_at;
    std::optional<std::chrono::seconds> _max_age;

};