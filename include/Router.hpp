#pragma once

#include <Route.hpp>

/// <summary>
/// 
/// The router handles all routes. Given a 
/// method, and a path, find the correct route
/// and execute it. 
/// 
/// </summary>
class Router {
public:
    Router() = default;

    void get(const std::string& path, RouteHandler handler);
    void post(const std::string& path, RouteHandler handler);
    void put(const std::string& path, RouteHandler handler);
    void patch(const std::string& path, RouteHandler handler);
    void remove(const std::string& path, RouteHandler handler);
    void head(const std::string& path, RouteHandler handler);
    void options(const std::string& path, RouteHandler handler);

    /// <summary>
    /// 
    /// Executes a route based off context. 
    /// 
    /// </summary>
    /// <param name="method"></param>
    /// <param name="path"></param>
    /// <param name="context"></param>
    /// <returns>Whether or not execution was successful</returns>
    bool dispatch(HttpMethod method, const std::string& path, Context& context) const;

    /// <summary>
    /// 
    /// Finds a route and returns a pointer to it
    /// based off a path, and method. Returns a 
    /// nullptr if the route cannot be found.
    /// 
    /// The parameters for this route is not returned. 
    /// We might want to include the params within this
    /// so we aren't calling the function twice. 
    /// 
    /// </summary>
    /// <param name=""></param>
    /// <param name="handler"></param>
    /// <returns>A pointer to a route</returns>
    [[nodiscard]] Route* find(HttpMethod method, const std::string& path);

    /// <summary>
    /// 
    /// Tests the router (very basic)
    /// 
    /// </summary>
    static void testRouter();

private:      

    /// <summary>
    /// 
    /// Converts a method enum into a number. 
    /// 
    /// </summary>
    /// <param name="method"></param>
    /// <returns>A number based off method index</returns>
    static size_t _method_index(HttpMethod method);
    
    /// <summary>
    /// 
    /// Compares two routes, checks if lhs if
    /// more specific than rhs. 
    /// 
    /// </summary>
    /// <param name="lhs"></param>
    /// <param name="rhs"></param>
    /// <returns>True if lhs is more specific than or equal to rhs</returns>
    static bool _compare_routes(const Route& lhs, const Route& rhs);

    /// <summary>
    /// 
    /// Adds a new route to the router. Sorts 
    /// and checks for duplicated. 
    /// 
    /// </summary>
    /// <param name="method"></param>
    /// <param name="path"></param>
    /// <param name="handler"></param>
    void _add_route(HttpMethod method, const std::string& path, RouteHandler handler);

    /// <summary>
    /// 
    /// Sorts the routes based off specificity 
    /// 
    /// </summary>
    /// <param name="method"></param>
    void _sort_routes(HttpMethod method);

    /// <summary>
    /// 
    /// Checks if there is another route
    /// within the the array of routes. 
    /// 
    /// </summary>
    /// <param name="route"></param>
    void _check_for_duplicate(const Route& route) const;

private:
    static constexpr size_t METHOD_COUNT = 7;

    std::array<std::vector<Route>, METHOD_COUNT> _routes;


};