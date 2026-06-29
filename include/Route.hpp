#pragma once

#include <Context.hpp>

#include <functional>
#include <vector>

enum class HttpMethod {
    Get,
    Post,
    Put,
    Patch,
    Delete,
    Head,
    Options
};

using RouteHandler = std::function<void(Context&)>;

/// <summary>
/// 
/// Route represents one route. It holds
/// and encapsulates the handler, pattern,
/// and http method. It is designed to simply
/// hold one registered endpoint. It does not
/// allow wildcards, and only parameter and static
/// paths. Operations include:
///  - Construction
///  - Getting (method, pattern, specificity, etc.)
///  - Executing the handler
/// 
/// </summary>
class Route {
public:
    Route(HttpMethod method, const std::string& pattern, RouteHandler handler);

    bool operator==(const Route& other) const;

    /// <summary>
    /// 
    /// Gets the method. 
    /// 
    /// </summary>
    /// <returns>The method</returns>
    [[nodiscard]] HttpMethod method() const noexcept;

    /// <summary>
    /// 
    /// Gets the pattern.
    /// 
    /// </summary>
    /// <returns>The pattern</returns>
    [[nodiscard]] const std::string& pattern() const noexcept;

    /// <summary>
    /// 
    /// Gets the specificity.
    /// 
    /// </summary>
    /// <returns>The specificity</returns>
    [[nodiscard]] int specificity() const noexcept;

    /// <summary>
    /// 
    /// Gets the handler of the route. 
    /// 
    /// </summary>
    /// <returns>The handler of the route</returns>
    [[nodiscard]] RouteHandler handler() const noexcept;

    /// <summary>
    /// 
    /// Checks whether the requestPath and parameters match
    /// the pattern given at construction. 
    /// 
    /// </summary>
    /// <param name="requestPath"></param>
    /// <param name="parameters"></param>
    /// <returns>True if the requestPath matches the pattern</returns>
    [[nodiscard]] bool matches(const std::string& requestPath,
        std::unordered_map<std::string, std::string>& parameters) const;

    /// <summary>
    /// 
    /// Executes the handler based off the context.
    /// 
    /// </summary>
    /// <param name="context"></param>
    void _execute(Context& context) const;

    /// <summary>
    /// 
    /// Tests the route function to ensure it works properly
    /// 
    /// </summary>
    static void testRoute();

private:
    /// <summary>
    /// 
    /// Checks whether a segment is a parameter.
    /// 
    /// </summary>
    /// <param name="segment"></param>
    /// <returns>True if the segment is a parameter</returns>
    [[nodiscard]] static bool _is_parameter(std::string_view segment) noexcept;

    /// <summary>
    /// 
    /// Normalizes the path. 
    /// 
    /// </summary>
    /// <param name="path"></param>
    /// <returns>The normalized path</returns>
    [[nodiscard]] static std::string _normalize_path(std::string path);

    /// <summary>
    /// 
    /// Splits the path into segments based off '/'
    /// 
    /// </summary>
    /// <param name="path"></param>
    /// <returns>The segments split by the path</returns>
    [[nodiscard]] static std::vector<std::string> _split_path(std::string_view path);

    /// <summary>
    /// 
    /// Calculates the specificity of the path based off
    /// how much static segments, and parametic segments
    /// there are. 
    /// 
    /// </summary>
    /// <param name="segments"></param>
    /// <returns>The specificity calculated based off static routes</returns>
    [[nodiscard]] static int _calculate_specificity(const std::vector<std::string>& segments) noexcept;

    /// <summary>
    /// 
    /// Validates that the path is regular. 
    /// 
    /// </summary>
    void _validate_path() const;

private:
    HttpMethod _method;
    std::string _pattern;
    RouteHandler _handler;

    std::vector<std::string> _segments;

    int _specificity;
};