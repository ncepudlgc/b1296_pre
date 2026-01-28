#include "WebSocketClient.h"
#include "Logger.h"
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <thread>
#include <chrono>

void print_usage() {
    std::cout << "\nAvailable Commands:\n"
              << "  sub <symbol1> [symbol2] ... - Subscribe to symbols (e.g., sub AAPL GOOGL)\n"
              << "  unsub <symbol1> [symbol2] ... - Unsubscribe from symbols\n"
              << "  help                        - Show this help message\n"
              << "  exit                        - Disconnect and close the application\n" << std::endl;
}

int main() {
    // Configure logging for different classes
    // Example: WebSocketClient logs all levels, Main logs only info and errors
    Logger::configureClassLogLevel("WebSocketClient", {
        LogLevel::DEBUG, LogLevel::INFO, LogLevel::WARNING, LogLevel::ERROR
    });
    Logger::configureClassLogLevel("Main", {
        LogLevel::INFO, LogLevel::ERROR
    });
    
    // Set log file path
    Logger::setLogFile("twelvedata_client.log");
    
    Logger& mainLogger = Logger::getLogger("Main");
    mainLogger.info("Application started");
    
    std::string api_key;
    std::cout << "Please enter your Twelve Data API key: ";
    std::getline(std::cin, api_key);

    if (api_key.empty() || api_key == "YOUR_API_KEY") {
        mainLogger.error("Invalid or empty API key provided");
        std::cerr << "A valid API key is required." << std::endl;
        Logger::close();
        return 1;
    }

    WebSocketClient ws_client;
    ws_client.connect(api_key);
    mainLogger.info("WebSocket client connection initiated");

    // Give time for the connection to establish
    std::this_thread::sleep_for(std::chrono::seconds(3));

    print_usage();

    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) {
            break; // Exit on EOF
        }

        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string command;
        ss >> command;

        std::vector<std::string> symbols;
        std::string symbol;
        while (ss >> symbol) {
            symbols.push_back(symbol);
        }

        if (command == "sub") {
            if (symbols.empty()) {
                std::cout << "Usage: sub <symbol1> [symbol2] ..." << std::endl;
            } else {
                ws_client.subscribe(symbols);
            }
        } else if (command == "unsub") {
            if (symbols.empty()) {
                std::cout << "Usage: unsub <symbol1> [symbol2] ..." << std::endl;
            } else {
                ws_client.unsubscribe(symbols);
            }
        } else if (command == "help") {
            print_usage();
        } else if (command == "exit") {
            break;
        } else {
            std::cout << "Unknown command: " << command << std::endl;
            print_usage();
        }
    }

    mainLogger.info("Closing connection and shutting down");
    std::cout << "Closing connection..." << std::endl;
    ws_client.close();
    std::cout << "Goodbye!" << std::endl;
    
    Logger::close();
    return 0;
}
