#include <Session.hpp>

#include <cassert>
#include <iostream>

using namespace Auth;

int main() {
	{
		std::cout << "Session test\n";
		Database db("localhost", 5432, "test_admin_edusync", "c00l_p@$s", "edusynctestdb", 1);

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

			SessionManager mng(db);

			auto id = mng.createSession(1);
			auto session = mng.authenticate(id);

			std::cout << "Session id: " << id << "\n";
			assert(session->userId() == 1);

			mng.saveAll();
			mng.clear();

			std::cout << "Cleared sessions\n";

			mng.load();

			auto s = mng.authenticate(id);
			assert(s != nullptr);
			assert(s->userId() == 1);
		}
		catch (const std::exception& e) {
			std::cout << "Error occurred: " << e.what() << "\n";
		}

		db.execute("DROP TABLE IF EXISTS sessions");

		std::cout << "Session test success\n";
	}

	return 0;
}