#include <Database.hpp>

#include <Logger.hpp>

#include <format>
#include <iostream>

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
        LogManager::database()->error("There was a connection error: {}", e.what());
    }
    catch (...) {
        LogManager::database()->error("There was an unknown connection error");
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

void Database::testDB() {
    std::cout << "Database test\n";

    try {
        std::cout << "Basic Database test\n";

        Database db("localhost", 5432, "test_admin_edusync", "c00l_p@$s", "edusynctestdb", 1);

        std::cout << "Health check: " << db.healthCheck() << "\n";

        db.execute("INSERT INTO test_users (name, email, is_active, metadata) VALUES ($1, $2, $3, $4)",
            "alice_test", "alice@example.com", true, "{\"role\": \"admin\"}");

        db.execute("INSERT INTO test_users (name, email, is_active, metadata) VALUES ($1, $2, $3, $4)",
            "bob_test", "bob@example.com", false, "{\"role\": \"user\"}");

        DBResult r = db.query("SELECT * FROM test_users LIMIT 5");

        std::cout << "Alice: \n";

        std::cout << "Id: " << r[0][0] << "\n";
        std::cout << "Name: " << r[0][1] << "\n";
        std::cout << "Email: " << r[0][2] << "\n";
        std::cout << "Is active: " << r[0][3] << "\n";

        std::cout << "Bob: \n";

        std::cout << "Id: " << r[1][0] << "\n";
        std::cout << "Name: " << r[1][1] << "\n";
        std::cout << "Email: " << r[1][2] << "\n";
        std::cout << "Is active: " << r[1][3] << "\n";

        db.execute("DELETE FROM test_users WHERE id = $1", r[0].get<int>(0));
        db.execute("DELETE FROM test_users WHERE id = $1", r[1].get<int>(0));

        db.execute("TRUNCATE TABLE test_users RESTART IDENTITY");

        std::cout << "Basic Database test success\n";

        std::cout << "Stress test\n";

        constexpr auto TEST_DURATION = std::chrono::seconds(10);

        db.execute(R"(
            CREATE TABLE IF NOT EXISTS benchmark_users (
                id SERIAL PRIMARY KEY,
                name TEXT NOT NULL,
                email TEXT NOT NULL,
                created_at TIMESTAMP DEFAULT NOW()
            )
        )");

        db.execute("TRUNCATE TABLE benchmark_users RESTART IDENTITY");

        // Write Test
        std::atomic<uint64_t> writeCount = 0;

        auto writeStart = std::chrono::steady_clock::now();

        while (std::chrono::steady_clock::now() - writeStart < TEST_DURATION) {
            db.execute(
                "INSERT INTO benchmark_users (name, email) VALUES ($1, $2)",
                "benchmark_user",
                "benchmark@example.com"
            );

            ++writeCount;
        }

        auto writeSeconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - writeStart).count();

        std::cout
            << "Writes: "
            << writeCount
            << " operations in "
            << writeSeconds
            << " seconds\n";

        std::cout
            << "Write throughput: "
            << (writeCount / writeSeconds)
            << " writes/sec\n";

        // Read Test
        std::atomic<uint64_t> readCount = 0;

        auto readStart = std::chrono::steady_clock::now();

        while (std::chrono::steady_clock::now() - readStart < TEST_DURATION) {
            auto result =
                db.query(
                    "SELECT id, name, email "
                    "FROM benchmark_users "
                    "ORDER BY id DESC "
                    "LIMIT 1"
                );

            (void)result;

            ++readCount;
        }

        auto readSeconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - readStart).count();

        std::cout
            << "Reads: "
            << readCount
            << " operations in "
            << readSeconds
            << " seconds\n";

        std::cout
            << "Read throughput: "
            << (readCount / readSeconds)
            << " reads/sec\n";

        db.execute("DROP TABLE benchmark_users");

        std::cout << "Stress test success\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Error occurred: " << e.what() << "\n";
    }
    catch (...) {
        std::cerr << "Error occurred\n";
    }
}