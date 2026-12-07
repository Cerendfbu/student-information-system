#include <iostream>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <pqxx/pqxx>

// Read environment variables
std::string getEnv(const char* name) {
    const char* value = std::getenv(name);

    if (value == nullptr || *value == '\0') {
        throw std::runtime_error(
            std::string("Missing environment variable: ") + name
        );
    }

    return value;
}

// Escape connection parameter values
std::string quoteValue(const std::string& value) {
    std::string result = "'";

    for (char ch : value) {
        if (ch == '\'' || ch == '\\') {
            result += '\\';
        }
        result += ch;
    }

    return result + "'";
}

int main() {
    std::cout << "Student Information System" << std::endl;

    try {
        // Prepare database connection information
        std::string connectionInfo =
            "host=" + quoteValue(getEnv("DB_HOST")) +
            " port=" + quoteValue(getEnv("DB_PORT")) +
            " dbname=" + quoteValue(getEnv("POSTGRES_DB")) +
            " user=" + quoteValue(getEnv("POSTGRES_USER")) +
            " password=" + quoteValue(getEnv("POSTGRES_PASSWORD")) +
            " connect_timeout=5";

        pqxx::connection connection(connectionInfo);

        // Test the database connection
        pqxx::work transaction(connection);
        pqxx::result result = transaction.exec("SELECT 1");
        transaction.commit();

        if (result[0][0].as<int>() == 1) {
            std::cout << "Database connection successful."
                      << std::endl;
        }

        return 0;

    } catch (const std::exception&) {
        std::cerr << "Database connection failed."
                  << std::endl;
        return 1;
    }
}