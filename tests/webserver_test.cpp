#include <WebServer.hpp>
#include <httplib.h>

#include <cassert>
#include <chrono>
#include <thread>

int main() {
    Database db("localhost", 5432,
        "test_admin_edusync",
        "c00l_p@$s",
        "edusynctestdb",
        1);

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

    return 0;
}