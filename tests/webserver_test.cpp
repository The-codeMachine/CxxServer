#include <WebServer.hpp>
#include <httplib.h>

#include <cassert>
#include <chrono>
#include <thread>

int main() {
    std::cout << "WebServer test\n";
    Database db("localhost", 5432,
        "test_admin_edusync",
        "c00l_p@$s",
        "edusynctestdb",
        1);

    try {
        db.execute(R"(
            CREATE TABLE IF NOT EXISTS sessions (
                primary_id BIGSERIAL PRIMARY KEY,
                inputted_id VARCHAR(255) NOT NULL,
                user_id BIGINT NOT NULL,
                valid BOOLEAN DEFAULT FALSE,
                created_at TIMESTAMP WITH TIME ZONE DEFAULT NULL,
                last_accessed TIMESTAMP WITH TIME ZONE DEFAULT NULL,
                expires_at TIMESTAMP WITH TIME ZONE DEFAULT NULL
            )
        )");

        WebServer srv(db);

        srv.get("/", [](Context& ctx) {
            ctx.text(200, "Hello!");
            });

        srv.post("/hi", [](Context& ctx) {
            assert(ctx.body() == "Test Body");
            ctx.text(200, "Success");
            });

        std::thread server([&] {
            srv.listen("127.0.0.1", 8080);
            });

        std::this_thread::sleep_for(std::chrono::milliseconds(100));

        httplib::Client client("127.0.0.1", 8080);

        {
            auto res = client.Get("/");
            assert(res);
            assert(res->status == 200);
            assert(res->body == "Hello!");
        }

        {
            auto res = client.Post("/hi", "Test Body", "text/plain");
            assert(res);
            assert(res->status == 200);
            assert(res->body == "Success");
        }

        srv.stop();
        server.join();
    }
    catch (const std::exception& e) {
        std::cerr << "Error occurred: " << e.what() << "\n";
    }

    db.execute("DROP TABLE IF EXISTS sessions");

    std::cout << "WebServer test success\n";

    return 0;
}