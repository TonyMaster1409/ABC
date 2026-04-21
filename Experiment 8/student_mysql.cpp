#include <iostream>
#include <iomanip>
#include <memory>
#include <string>

// MySQL Connector/C++ headers
#include <cppconn/driver.h>
#include <cppconn/exception.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>
#include <cppconn/resultset.h>
#include <mysql_connection.h>
#include <mysql_driver.h>
p
using namespace std;
using namespace sql;

int main() {
    try {
        // 1. Get MySQL Driver instance
        sql::mysql::MySQL_Driver *driver = sql::mysql::get_mysql_driver_instance();

        // 2. Connection properties (recommended for better reliability)
        sql::ConnectOptionsMap connection_properties;
        connection_properties["hostName"]     = "127.0.0.1";
        connection_properties["port"]         = 3306;
        connection_properties["userName"]     = "root";
        connection_properties["password"]     = "your_password";   // ← CHANGE THIS
        connection_properties["schema"]       = "college";         // Optional: set schema directly
        connection_properties["OPT_RECONNECT"] = true;             // Auto-reconnect if connection drops

        // 3. Establish connection
        unique_ptr<sql::Connection> con(driver->connect(connection_properties));

        // If you didn't set schema in properties, do it here:
        // con->setSchema("college");

        cout << "✅ Connected to MySQL Database 'college' successfully!\n\n";

        // ======================
        // INSERT using PreparedStatement (Safe from SQL Injection)
        // ======================
        unique_ptr<sql::PreparedStatement> pstmt(
            con->prepareStatement(
                "INSERT INTO student (name, age, course, email) VALUES (?, ?, ?, ?)"
            )
        );

        pstmt->setString(1, "Ayuj Jeet");
        pstmt->setInt(2, 22);
        pstmt->setString(3, "cyber security");
        pstmt->setString(4, "ayuj.jeet@example.com");

        int rowsInserted = pstmt->executeUpdate();

        cout << "✅ Record inserted successfully! Rows affected: " << rowsInserted << "\n\n";

        // ======================
        // SELECT all records
        // ======================
        unique_ptr<sql::PreparedStatement> pstmtSelect(
            con->prepareStatement(
                "SELECT id, name, age, course, email FROM student ORDER BY id"
            )
        );

        unique_ptr<sql::ResultSet> res(pstmtSelect->executeQuery());

        cout << "📋 All Students in Database:\n";
        cout << "------------------------------------------------------------\n";
        cout << left
             << setw(5)  << "ID" 
             << setw(20) << "Name" 
             << setw(8)  << "Age" 
             << setw(25) << "Course" 
             << "Email" << "\n";
        cout << "------------------------------------------------------------\n";

        bool hasRecords = false;
        while (res->next()) {
            hasRecords = true;
            cout << left
                 << setw(5)  << res->getInt("id")
                 << setw(20) << res->getString("name")
                 << setw(8)  << res->getInt("age")
                 << setw(25) << res->getString("course")
                 << res->getString("email") << "\n";
        }

        if (!hasRecords) {
            cout << "No records found.\n";
        }

        cout << "------------------------------------------------------------\n";

    }
    catch (sql::SQLException &e) {
        cout << "❌ MySQL Error: " << e.what() << endl;
        cout << "Error Code: " << e.getErrorCode() << endl;
        cout << "SQLState: " << e.getSQLState() << endl;
    }
    catch (std::exception &e) {
        cout << "❌ Standard Exception: " << e.what() << endl;
    }

    cout << "\nProgram completed.\n";
    return 0;
}