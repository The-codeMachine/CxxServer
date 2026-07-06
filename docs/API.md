# API 

This is a main markdown document for all of the APIs. Here is a simple table of contents for ease of use. Our
services are listed in alphabetical order:
- [API](#api)
  - [Context](#context)
  - [Cookie Options](#cookie-options)
  - [Database](#database)
  - [Database Wrapper Classes](#database-wrapper-classes)
    - [DBResult](#dbresult)
    - [DBRow](#dbrow)
  - [Logger](#logger)
  - [Route](#route)
  - [Router](#router)
  - [Session](#session)
  - [Session manager](#session-manager)
  - [WebServer](#webserver)
- [Note of Code Documentation](#note-of-code-documentation)

The middleware API are found in the file Middleware-API.md in this directory. (P.S. Make a link to it).

## Context

Context is responsible for handling ```httplib::Request```, and ```httplib::Response``` objects. It handles
cookies, route parameters, request ids, and locals (so middleware can communicate with each other). It
gives access to the body (as text, and JSON). 

Context is passed through every route handler, and middleware. Its lifetime is the execution of the route 
handler. Its main purpose is to give access to the request's data to middleware, and the route handler. 

Operations include:
 - Construction
 - Getting (method, path, head, cookie, query, path paramter)
 - Sending data (through JSON, text, HTML, or redirect)
 - Setting (header, or cookie)
 - Clearing a cookie
 - Getting its database reference (might be depricated, or removed soon because it encourages middleware to
 have business logic)
 - Getting/Setting/Destroying its session
 - Checking if it has responded yet (data prepared to be sent)
 - Getting the request id
 - Insert/Getting a value from locals

## Cookie Options

It controls all of the values that describe a cookie. It keeps the cookie construction out of route handlers. 
It gives one secure, and consistent place to enforce defaults. 

Operations include:
 - Construction
 - Getting (of all the variables listed below)
 - Setting (of all the variables listed below)

Variables include:
 - Path
 - Name
 - Value
 - Domain
 - Secure
 - Same Site Policy (Strict, Lax, None)
 - Expiration date
 - Max Age
 - Http Only

Default construction sets secure to true, http only to true, and same site to true. 

## Database

This is the public interface for the database. It uses PostgreSQL through libpqxx. It allows you to get a result, or
execute a result. This is a move only object. When constructing the database you must specify the:
 - Host
 - Port
 - User
 - Password
 - Name
 - Worker count (default = 1)

The password is clearerd from memory in all cases of a copy, but you must securely get the password through secrets elsewhere. 
Functions through exceptions. Full list of operations include:
 - Execute a query (INSERT, UPDATE, DELETE)
 - Get a value (GET)
 - Scalar (GETs a value from the database, can return null)

Getting a value (either scalar, or GET) returns a [DBResult](#DBResult). 

## Database Wrapper Classes

### DBResult

DBResult is a small wrapper class around ```pqxx::result```. It represents a list of rows. Construction is only possible
through ```pqxx::result```. Operations include:
 - Getting the size
 - Getting whether or not its empty
 - Getting a row

Getting a row returns a [DBRow](#dbrow), another wrapper. 

### DBRow 

This is another wrapper function. This represents one row from a result. Construction is only possible through ```pqxx::row_ref```. 
Operations include:
 - Getting a value (with ```std::optional```, or without)
 - Checking whether a column is null 

All the getting functions are template functions. You can access columns through:
 - ```[]``` operator
 - get<T> (returns the object or throws)
 - getOptional (will return an ```std::optional```)

You can get columns through name or by index (we recommend index for quicker access).

## Logger

This is the logger system, or LogManager. It uses a namespace instead of a singleton class. Before using the loggers remember to call
```initialize``` to create all the loggers. Depending on which logger you would like to access, call that function (e.g. you want a logger
for security, use the ```LogManager::security``` function). These functions return a ```spdlog::logger```. These loggers rotate daily at
midnight, and use the format: ```[log level] [YYYY-MM-DD HH:MM:SS] message```. Currently all loggers supported include: 
 - Access
 - Audit
 - Database
 - Request
 - Security

## Route

Route is designed to encapsulate the handler, pattern, and method for a specific route. It does not support wildcards currently, but handles
both static, and parametic paths fine. Route represents one registered endpoint. Currently operations include:
 - Construction (construction with method, pattern, and handler)
 - Comparison (```==``` operator)
 - Get the method, pattern, specificity, and handler
 - Check if the pattern and route match (e.g. ```/users/:id``` matches ```/users/42```)
 - Execute the route handler 

The specificity of the route is based off the location and amount of parameters. 

## Router

The router simply handles all routes. Given a method, and a path it will find the correct route, and execute it. It allows you to add routes (of different
types, GET, POST, etc.). Operations include:
 - The construction of a route out of these types:
  - GET
  - POST
  - PUT
  - PATCH
  - REMOVE
  - HEAD
  - OPTIONS
 - Dispatch a route (executes it based off method, and path)
 - Find a route (based off method, and path)

## Session

Session is found inside the Auth namespace. Session handles Session information (simple access, updating, deleting, getting). It is a moveable, and copyable
object. Full list of operations include:
 - Getting the id
 - Getting the user id
 - Getting the creation time
 - Getting the last accessed time
 - Getting the expiration time
 - Checking if the session is still valid
 - Checking if the session is expired
 - Updating the last accessed time
 - Forcing the session to logout

## Session manager

Session Manager manages all sessions. It is non-moveable, and non-copyable. It handles all of the sessions. It is multithread safe. Operations include:
 - Creating a session
 - Inserting a session (already created session)
 - Authenticate a session
 - Lookup a session (optional, or non-optional)
 - Invalidate/remove sessions
 - Cleanup all expired sessions
 - Remove all sessions
 - Load sessions (from a database)
 - Save a session (to a database)
 - Save all sessions (to a database)
 - Get the amount of sessions

If you are loading/saving sessions to the database, ```SessionManager``` expects a PostgreSQL table similar to, or exactly the same as:
``` SQL
CREATE TABLE sessions (
 primary_id BIGSERIAL PRIMARY KEY,
 inputted_id VARCHAR(255) NOT NULL,
 user_id BIGINT NOT NULL,
 valid BOOLEAN DEFAULT FALSE,
 created_at TIMESTAMP WITH TIME ZONE DEFAULT NULL,
 last_accessed TIMESTAMP WITH TIME ZONE DEFAULT NULL,
 expires_at TIMESTAMP WITH TIME ZONE DEFAULT NULL
);
```

## WebServer

```WebServer``` is the main object of this entire library. It owns everything (```Router```, ```SessionManager```, etc.). This class will:
 - Register HTTP methods
 - Recieve requests
 - Create contexts
 - Call the router
 - Send a response

Full operations include:
 - Construction
 - Make the server listen
 - Make the server stop
 - Check if the server is running
 - Register all types of routes
 - Use a specific middleware
 - Get the router reference
 - Get the session manager reference
 - Get the database reference


HEAD methods will silently not be added. This is because ```httplib``` does not have a builtin HEAD method anymore. We will add a wrapper 
around GET later, but for now it is out of the scope.  

# Note of Code Documentation

The documentation found within the code is more up-to-date, and comprehensive. This just gives you a basic overview of each class, but the 
documentation in the code will provide a more full view of each function. 