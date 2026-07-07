#include <Database.hpp>

#include <Logger.hpp>

#include <format>

DBRow::DBRow(const pqxx::row_ref& row) : _row(row) {}

bool DBRow::isNull(std::string column) const {
    return _row[column].is_null();
}

bool DBRow::isNull(size_t column) const {
    return _row[column].is_null();
}

DBResult::DBResult(pqxx::result result) : _result(result) {}

size_t DBResult::size() const {
    return _result.size();
}

bool DBResult::empty() const {
    return _result.empty();
}

DBRow DBResult::operator[](size_t row) const {
    return DBRow(_result[row]); // _result[row] is a pqxx::row_ref
}

std::string DBRow::operator[](size_t column) const {
    return get<std::string>(column);
}

// Escape backslashes and single quotes, then surround with single quotes.
// This ensures libpq will parse values containing special characters
// (spaces, @, $, etc.) correctly.
static inline std::string _quote(const std::string& v) {
    if (v.empty())
        return std::string("''");

    std::string esc;
    esc.reserve(v.size() * 2);
    for (char c : v) {
        if (c == '\\' || c == '\'') {
            esc.push_back('\\');
            esc.push_back(c);
        }
        else {
            esc.push_back(c);
        }
    }

    return std::string("'") + esc + "'";
}

Database::Database(const std::string& host, uint16_t port, const std::string& user,
	const std::string& password, const std::string& dbname,
	size_t worker_count) {
    if (worker_count == 0) 
        throw std::invalid_argument("worker_count must be at least 1");

    _connection_string = std::format(
        "host={} port={} user={} password={} dbname={}",
        _quote(host), port, _quote(user), _quote(password), _quote(dbname)
    );
    
    _workers.reserve(worker_count);
    for (size_t i = 0; i < worker_count; ++i) {
        _workers.emplace_back(&Database::_worker_loop, this);
    }
}

Database::~Database() {
    {
        std::lock_guard lock(_mutex);
        _stopping = true;
    }

    _cv.notify_all();

    for (auto& worker : _workers) {
        if (worker.joinable())
            worker.join();
    }
}

void Database::_enqueue(std::unique_ptr<Task> task) {
    {
        std::lock_guard lock(_mutex);

        if (_stopping)
            throw std::runtime_error("Database shutting down");

        _tasks.push(std::move(task));
    }

    _cv.notify_one();
}

void Database::_worker_loop() {
    try {
        pqxx::connection conn(_connection_string);

        while (true) {
            std::unique_ptr<Task> task;

            {
                std::unique_lock lock(_mutex);

                _cv.wait(lock, [this] {
                    return _stopping || !_tasks.empty();
                    });

                if (_stopping && _tasks.empty()) {
                    return;
                }

                task = std::move(_tasks.front());

                _tasks.pop();
            }

            task->execute(conn);
        }
    }
    catch (const std::exception& e) {
        LogManager::database().error("There was a connection error: {}", e.what());
    }
    catch (...) {
        LogManager::database().error("There was an unknown connection error");
    }
}

bool Database::healthCheck() const {
    try
    {
        pqxx::connection conn(_connection_string);

        pqxx::read_transaction txn(conn);

        txn.exec("SELECT 1");

        return true;
    }
    catch (...)
    {
        return false;
    }
}
