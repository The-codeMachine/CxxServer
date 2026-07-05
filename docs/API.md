# API 

This is a main markdown document for all of the APIs. Here are all the services we describe
in this document (listed in alphabetical order):
 - [Context](#Context)
 - [CookieOptions](#Cookie-Options)
 - [Database](#Database)
 - [Logger](#Logger)
 - [Route](#Route)
 - [Router](#Router)
 - [Session](#Session)
 - [WebServer](#Web-Server)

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