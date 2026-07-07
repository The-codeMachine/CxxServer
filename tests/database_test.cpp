#include <Database.hpp>

#include <iostream>

int main() {

    std::cout << "Database test\n";

    try {
        std::cout << "Basic Database test\n";

        Database db("localhost", 5432, "test_admin_edusync", "c00l_p@$s", "edusynctestdb", 1);

        std::cout << "Health check: " << db.healthCheck() << "\n";

        db.execute(R"(
                CREATE TABLE IF NOT EXISTS test_users (
                    id SERIAL PRIMARY KEY,
                    name VARCHAR(50) NOT NULL,
                    email VARCHAR(100) NOT NULL UNIQUE,
                    is_active BOOLEAN DEFAULT TRUE,
                    metadata JSONB,
                    created_at TIMESTAMPTZ DEFAULT CURRENT_TIMESTAMP
                );
            )");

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

        db.execute("TRUNCATE TABLE test_users");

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

        db.execute("DROP TABLE test_users");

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