# CxxServer Roadmap — Alpha Release

This document summarizes the work required to bring CxxServer to a stable Alpha release. It contains: a high-level roadmap, a prioritized task list (bugs, feature work, refactors), and an estimated schedule. The estimated total time for the listed work is ~3 weeks of focused engineering effort (see timeline below). Actual time will vary depending on developer availability, CI cycles, and testing.

---

## Goals for Alpha

- Fix critical correctness and compilation issues.
- Add automated builds and CI (Windows + Linux), and unit tests for core components.
- Harden core APIs (routing, sessions, DB) and fix security-sensitive bugs (cookies, session handling, crypto use).
- Basic documentation, examples, and packaging guidance for Windows (Visual Studio) and Linux (CMake).

---

## Executive summary of findings (quick)

- Several correctness bugs that will prevent proper operation or produce unexpected behavior (cookie handling, route params, session cookie name mismatch, logger initialization index bug, string concatenation errors).
- No automated tests or CI present.
- No release docs (README, CONTRIBUTING, LICENSE).
- Missing param propagation from Router -> Context (route parameters not injected), and several debug std::cout usages.
- Some API behaviors are overly strict or incorrect (Context::setCookie compares cookie.path() to request path and cookie.domain() to Host header — this blocks cookie setting).

---

## Critical bugs to fix (highest priority)

1. Cookie handling prevents cookies from being set and may not compile.
   - Files: src/context.cpp, include/CookieOptions.hpp, include/Context.hpp
   - Action: Remove/relax the incorrect early-return in Context::setCookie (do not compare path to request path or domain to header directly). Properly format cookie attributes. Convert numeric Max-Age to string before concatenation. Ensure Set-Cookie header is appended, not overwritten if multiple cookies are set.

2. Session cookie name mismatch and authentication flow.
   - Files: src/middleware/authentication.cpp, src/context.cpp
   - Action: Standardize cookie name (e.g., "session_id"). Make destroySession clear the same cookie name. Authentication middleware should set session and call next() exactly once.

3. Route parameters are not propagated into Context/request path params.
   - Files: src/router.cpp, include/Router.hpp, include/Context.hpp
   - Action: When a route matches, populate the httplib::Request::path_params (or Context::_route_params) before executing the route handler. Consider exposing an internal method to set params in Context.

4. Logger initialization index bug: security logger overwrites access logger.
   - Files: src/logger.cpp, include/Logger.hpp
   - Action: Fix index for creating the security logger. Use std::filesystem::path concatenation to compose log file paths safely.

5. String concatenation and formatting errors.
   - Files: src/context.cpp (MaxAge concatenation), src/webserver.cpp (typo in error message: "Intertnal...")
   - Action: Use std::to_string or std::format to build strings. Fix typos.

6. Context::setCookie: check for correct behavior and ensure multiple cookies can be set (Set-Cookie can appear multiple times).

7. Unused/incorrect code paths that call next() twice in authentication middleware.

---

## Features to implement (Alpha-scope)

- Proper route parameter injection into Context and convenience accessors (Context::param already exists but needs data).
- HEAD method support (either via wrapper to GET handlers or explicit implementation).
- Graceful shutdown handling (signals / stop semantics) and health-check endpoint.
- Simple example app and minimal sample routes demonstrating sessions, JSON, and DB usage (put under examples/ or samples/).

---

## Refactors and code-quality improvements

- Replace scattered std::cout debug prints with LogManager calls; remove debugging traces left in SessionManager::insertSession and SessionManager::load/save.
- Remove or gate test/demo functions that hardcode credentials (Database::testDB uses real-like credentials). Move to tests or examples and sanitize.
- Improve error messages and exceptions (avoid leaking secrets).
- Encapsulate cookie formatting into a helper (to make setCookie readable and testable).
- Ensure thread-safety and exception-safety where appropriate (Database worker loop already attempts to handle exceptions; add better retry/backoff and meaningful error logs).

---

## Security & hardening

- Ensure session ids are sufficiently random and securely cleared from memory when invalidated (OpenSSL cleansing is used; confirm semantics are correct on all platforms).
- Use Secure and HttpOnly cookie defaults, SameSite Lax by default.
- Add TLS/HTTPS support & recommendation (integration with Httplib's SSL Server or reverse-proxy guidance).
- Avoid hardcoding DB credentials anywhere in code or docs; add configuration via environment variables or config file.

---

## Tests & CI

- Add unit tests for: Router/Route matching and specificity, Context cookie parsing and setters, Session creation/authenticate/cleanup, Database query/execute wrapper (mocking pqxx or integration test), Logger initialization (file creation not required in unit test), Middleware chaining.
- Add CI pipeline (GitHub Actions):
  - Build (Windows + Linux) using MSVC and g++/clang.
  - Run unit tests.
  - Run static analysis (clang-tidy, cppcheck) and formatting check (clang-format) optionally.

---

## Documentation

- Add top-level README.md with quickstart, build instructions for Windows (Visual Studio) and Linux (CMake), configuration, and example usage.
- Add CONTRIBUTING.md and LICENSE (pick an OSI-approved license).
- Add docs/API.md summarizing WebServer, Router, Context, SessionManager APIs and middleware contract.

---

## Packaging & Release

- Provide CI artifacts (ZIPs or release builds). For Alpha, publish a ZIP with headers, built DLL / static lib and example binary.
- Add versioning scheme (semantic versioning) and CHANGELOG.md.

---

## Suggested 3-week plan (rough)

- Week 1 (days 1-7):
  - Fix critical correctness and compilation issues (cookies, session cookie name, logger index, string concatenation, route param injection). Estimate: 3-5 dev days.
  - Add a small example app under examples/ demonstrating session login/logout and a simple route. Estimate: 1-2 days.

- Week 2 (days 8-14):
  - Add unit tests for Router, Route, Context, SessionManager core behaviors. Estimate: 3-4 days.
  - Add basic CI (GitHub Actions) to build and run tests on Windows + Linux. Estimate: 2 days.

- Week 3 (days 15-21):
  - Documentation (README, API docs, CONTRIBUTING). Estimate: 2 days.
  - Polish, add health-check endpoint, graceful shutdown, fix issues found by CI/tests, prepare Alpha release artifact. Estimate: 2-3 days.

Buffer/QA: 2–3 days for unforeseen issues, review, and final fixes.

---

## Priority checklist (short)

1. Fix cookie & session name bugs (critical).
2. Fix route param propagation (critical for route params to work).
3. Fix logger index and use filesystem paths correctly.
4. Remove debug prints and hard-coded credentials; sanitize test helpers.
5. Add unit tests for core modules.
6. Add CI for automated builds.
7. Add README, LICENSE, CONTRIBUTING, and examples.
8. Consider TLS, input validation, and further hardening.
