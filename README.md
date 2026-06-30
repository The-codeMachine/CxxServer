# CxxServer

This is a library that helps you develop SaaS applications. It comes with:
 - Authentication middleware
 - Logger middleware
 - The ability to make your own middleware
 - Sessions + SessionManager
 - Database (postgresql)
 - WebServer + Routes + Routers

This helps you build a comprehensive SaaS application easily. This is built in C++20, but is 
compatiable with C++17. 

## Limitations

Because this is a relatively new library you can expect many limitations. Again, we apologize for these
and are working hard to streamline your development process. We appreciate your patience:

 - Because we use Httplib, we are also limited by 32-bit programs. You may not use it because it has
not been tested. We apologize for this. 

 - Currently, Https is also not supported, but we are working on that quickly to make it a default, and
regular part of our system.

Please remember that this is a very unofficial library made simply for fun and for a few of my personal
projects. 

## Dependencies

Please keep in mind we are not responsible if our dependencies get hacked, missused, or have certain limitations
that we cannot change. We apologize for said issues. Here are all our dependencies (note that we are not including
our dependencies dependencies, there are simply too many):
 - libpqxx
 - httplib
 - nlohmann::json
 - spdlog

## Middleware

This library comes with a bunch of prebuilt middleware that you can use inside your project at any time. 
All of these middleware are inside ```include/middleware```. This includes header files with functions. 
The middleware function you want to add to the WebServer will be the one named ```_middleware_camelCaseName```.
All other functions may be ignored, although you can use them for other things. 

There may be other ```_middleware_``` functions. You may add all of them at once, and if there
are any ordering issues to be noted, it will be mentioned. 