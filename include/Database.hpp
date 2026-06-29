#pragma once

#include <pqxx/pqxx>

#include <condition_variable>
#include <future>
#include <memory>
#include <tuple>
#include <functional>
#include <mutex>
#include <optional>
#include <queue>
#include <string>
#include <thread>
#include <vector>
#include <type_traits>
#include <utility>

/// <summary>
/// 
/// This is a row from a query. It can return a value,
/// or return an optional value. Both can be anything. 
/// Operations include:
///  - Construction
///  - Getting a value (optional or not)
///  - Checking if it is null
/// 
/// </summary>
class DBRow {
public:
	explicit DBRow(const pqxx::row_ref& row);

	/// <summary>
	/// 
	/// Gets T from row[column]. Where column
	/// is the name of the column. 
	/// 
	/// </summary>
	/// <typeparam name="T"></typeparam>
	/// <param name="column"></param>
	/// <returns>The column as T</returns>
	template<typename T>
	T get(std::string_view column) const {
		return _row[column].as<T>();
	}

	/// <summary>
	/// 
	/// Gets T from row[column]. Where column
	/// is the name of the column. Returns an
	/// optional value. 
	/// 
	/// </summary>
	/// <typeparam name="T"></typeparam>
	/// <param name="column"></param>
	/// <returns>The column as T</returns>
	template<typename T> 
	std::optional<T> getOptional(std::string_view column) const {
		return _row[column].as<T>();
	}

	/// <summary>
	/// 
	/// Gets T from row[column]. Where column
	/// is the index of the column. 
	/// 
	/// </summary>
	/// <typeparam name="T"></typeparam>
	/// <param name="column"></param>
	/// <returns>The column as T</returns>
	template<typename T>
	T get(size_t column) const {
		return _row[column].as<T>();
	}

	/// <summary>
	/// 
	/// Gets T from row[column]. Where column
	/// is the index of the column. Returns an
	/// optional value. 
	/// 
	/// </summary>
	/// <typeparam name="T"></typeparam>
	/// <param name="column"></param>
	/// <returns>The column as T</returns>
	template<typename T>
	std::optional<T> getOptional(size_t column) const {
		return _row[column].as<T>();
	}

	/// <summary>
	/// 
	/// Checks if the row is null.
	/// 
	/// </summary>
	/// <param name="column"></param>
	/// <returns>Returns true if it is null, and false if not</returns>
	bool isNull(std::string column) const;

	/// <summary>
	/// 
	/// Checks if the row is null.
	/// 
	/// </summary>
	/// <param name="column"></param>
	/// <returns>Returns true if it is null, and false if not</returns>
	bool isNull(size_t column) const;

	/// <summary>
	/// 
	/// Gets the value at column as a string. 
	/// 
	/// </summary>
	/// <param name="column"></param>
	/// <returns>The value at column as a string</returns>
	std::string operator[](size_t column) const;

private:
	pqxx::row _row;

};

/// <summary>
/// 
/// This is a query result. It allows the user to
/// get the row from the query, and eventually the
/// columns within. Operations include:
///  - Construction
///  - Getting a database row (DBRow)
///  - Checking the size
///  - Checking if it is empty
/// 
/// </summary>
class DBResult {
public:
	explicit DBResult(pqxx::result result);

	/// <summary>
	/// 
	/// Checks the size of the result, and returns the
	/// number of rows.
	/// 
	/// </summary>
	/// <returns>The number of rows in the object</returns>
	size_t size() const;

	/// <summary>
	/// 
	/// Checks if the result is empty. 
	/// 
	/// </summary>
	/// <returns>True if the result is empty. </returns>
	bool empty() const;

	/// <summary>
	/// 
	/// Gets the row at index location. 
	/// 
	/// </summary>
	/// <param name="row"></param>
	/// <returns></returns>
	DBRow operator[](size_t row) const;

private:
	pqxx::result _result;

};

/// <summary>
/// 
/// This is the public interface for the database. It uses PostgreSQL.
/// It allows you to get a result, or execute a result. You can
/// construct a database with a specified host, port, user,
/// password, name, and worker count (optional). It is move only.
/// If there are any errors, the functions will throw a runtime
/// error (with the exception of healthCheck, which would simply 
/// return false if there are any errors). Operations include:
///  - Execute a query (INSERT, UPDATE, DELETE)
///  - Get a value (GET)
///  - Scalar (GETs a value from the database, can return null)
/// 
/// </summary>
class Database {
public:
	Database(const std::string& host, uint16_t port, const std::string& user,
		const std::string& password, const std::string& dbname,
		size_t worker_count = 1);

	~Database();

	Database(const Database&) = delete;
	Database& operator=(const Database&) = delete;

	/// <summary>
	/// 
	/// Querys a result from the PostgreSQL database.
	/// Any argument type, or amount can be added. 
	/// Used for commands like: GET.
	/// 
	/// </summary>
	/// <typeparam name="...Args"></typeparam>
	/// <param name="sql"></param>
	/// <param name="...args"></param>
	/// <returns></returns>
	template<typename... Args>
	DBResult query(const std::string& sql, Args&&... args) {
		auto task = std::make_unique<QueryTask<pqxx::result>>();
		auto future = task->promise.get_future();
		auto parameters = std::make_tuple(std::forward<Args>(args)...);

		task->fn = [sql, parameters](pqxx::connection& conn) {
			pqxx::read_transaction tx(conn);

			return std::apply([&](auto const&... values) {
					return tx.exec(sql, pqxx::params{values...});
					}, parameters);
				};

		_enqueue(std::move(task));

		return DBResult(future.get());
	}

	/// <summary>
	/// 
	/// Executes a query to the PostgreSQL database. 
	/// Any argument type, or amount can be used. 
	/// Used for commands like: UPDATE, INSERT,
	/// or DELETE.
	/// 
	/// </summary>
	/// <typeparam name="...Args"></typeparam>
	/// <param name="sql"></param>
	/// <param name="...args"></param>
	template<typename... Args>
	void _execute(const std::string& sql, Args&&... args) {
		auto task = std::make_unique<QueryTask<void>>();
		auto future = task->promise.get_future();
		auto parameters = std::make_tuple(std::forward<Args>(args)...);

		task->fn = [sql, parameters](pqxx::connection& conn) {
			pqxx::work tx(conn);

			std::apply([&](auto const&... values) {
					tx.exec(sql, pqxx::params{values...});
					}, parameters);

				tx.commit();
				};

		_enqueue(std::move(task));

		future.get();
	}

	/// <summary>
	/// 
	/// Gets a value from the PostgreSQL database. 
	/// Will attempt to convert the value to T. 
	/// Could also return null. Used for commands
	/// like: GET. Any amount, or type of arguments
	/// can be used.
	/// 
	/// </summary>
	/// <typeparam name="T"></typeparam>
	/// <typeparam name="...Args"></typeparam>
	/// <param name="sql"></param>
	/// <param name="...args"></param>
	/// <returns></returns>
	template<typename T, typename... Args> 
	std::optional<T> scalar(const std::string& sql, Args&&... args) {
		auto result = query(sql, std::forward<Args>(args)...);

		if (result.empty())
			return std::nullopt;

		if (result[0].empty())
			return std::nullopt;

		if (result[0][0].is_null())
			return std::nullopt;

		return result[0][0].as<T>();
	}

	/// <summary>
	/// 
	/// Checks the health of the connection to the PostgreSQL
	/// server. Checks if "SELECT 1" returns the correct value. 
	/// 
	/// </summary>
	/// <returns>True if the connection is good</returns>
	bool healthCheck() const;

	/// <summary>
	/// 
	/// Tests the database to ensure it works properly, 
	/// and gives the expected performance. 
	/// 
	/// </summary>
	static void testDB();

private:
	class Task {
	public:
		virtual ~Task() = default;
		virtual void _execute(pqxx::connection& conn) = 0;
	};

	template<typename ResultType>
	class QueryTask : public Task {
	public:
		std::promise<ResultType> promise;

		std::function<ResultType(pqxx::connection&)> fn;

		void _execute(pqxx::connection& conn) override {
			try {
				if constexpr (std::is_void_v<ResultType>) {
					fn(conn);
					promise.set_value();
				}
				else {
					promise.set_value(fn(conn));
				}
			}
			catch (...) {
				promise.set_exception(std::current_exception());
			}
		}
	};

	void _enqueue(std::unique_ptr<Task> task);

	void _worker_loop();

private:
	std::string _connection_string;

	std::vector<std::thread> _workers;

	std::queue<std::unique_ptr<Task>> _tasks;

	mutable std::mutex _mutex;
	std::condition_variable _cv;

	bool _stopping = false;

};