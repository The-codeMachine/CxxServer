#pragma once

#include <string>
#include <unordered_map>

class Session {
public:
    bool contains(const std::string& key) const;

    std::string get(const std::string& key) const;

    template<typename T>
    T get(const std::string& key) const {

    }

    template<typename T>
    void set(const std::string& key, const T& value) {

    }

    void remove(const std::string& key);

    void clear();

private:
    std::unordered_map<std::string, std::string> _values;

};

class SessionManager {
public:
    SessionManager();

    Session& getSession(const std::string& sessionId);

    std::string createSession();

    void destroySession(const std::string& sessionId);

private:
};