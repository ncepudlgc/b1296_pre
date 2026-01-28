#include <websocketpp/config/asio_client.hpp>
#include <websocketpp/client.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <sstream>
#include <nlohmann/json.hpp>

// Define types for convenience
typedef websocketpp::client<websocketpp::config::asio_tls_client> client;
typedef websocketpp::lib::shared_ptr<boost::asio::ssl::context> context_ptr;
using websocketpp::lib::placeholders::_1;
using websocketpp::lib::placeholders::_2;
using websocketpp::lib::bind;
using json = nlohmann::json;

class WebSocketClient {
public:
    // Constructor: initializes the client and sets up handlers.
    WebSocketClient() : m_is_open(false) {
        // Initialize the client
        m_client.init_asio();
        m_client.set_access_channels(websocketpp::log::alevel::none);
        m_client.set_error_channels(websocketpp::log::elevel::all);

        // Register event handlers
        m_client.set_open_handler(bind(&WebSocketClient::on_open, this, ::_1));
        m_client.set_close_handler(bind(&WebSocketClient::on_close, this, ::_1));
        m_client.set_fail_handler(bind(&WebSocketClient::on_fail, this, ::_1));
        m_client.set_message_handler(bind(&WebSocketClient::on_message, this, ::_1, ::_2));
        m_client.set_tls_init_handler(bind(&WebSocketClient::on_tls_init, this, ::_1));
    }

    // Connects to the WebSocket server in a separate thread.
    void connect(const std::string& api_key) {
        std::string uri = "wss://ws.twelvedata.com/v1/quotes/price?apikey=" + api_key;
        websocketpp::lib::error_code ec;
        client::connection_ptr con = m_client.get_connection(uri, ec);
        if (ec) {
            std::cerr << "Could not create connection: " << ec.message() << std::endl;
            return;
        }

        m_hdl = con->get_handle();
        m_client.connect(con);

        // Start the client's processing loop in a new thread
        m_client_thread = std::thread(&client::run, &m_client);
    }

    // Closes the WebSocket connection.
    void close() {
        if (!m_is_open) return;
        websocketpp::lib::error_code ec;
        m_client.close(m_hdl, websocketpp::close::status::going_away, "", ec);
        if (ec) {
            std::cerr << "Error closing connection: " << ec.message() << std::endl;
        }
        if (m_client_thread.joinable()) {
            m_client_thread.join();
        }
    }

    // Subscribes to a list of symbols.
    void subscribe(const std::vector<std::string>& symbols) {
        send_action("subscribe", symbols);
    }

    // Unsubscribes from a list of symbols.
    void unsubscribe(const std::vector<std::string>& symbols) {
        send_action("unsubscribe", symbols);
    }

private:
    // Generic method to send subscribe/unsubscribe actions.
    void send_action(const std::string& action, const std::vector<std::string>& symbols) {
        if (!m_is_open) {
            std::cerr << "Connection is not open. Cannot send message." << std::endl;
            return;
        }
        
        std::stringstream ss;
        for(size_t i = 0; i < symbols.size(); ++i) {
            if(i != 0) ss << ",";
            ss << symbols[i];
        }

        json msg = {
            {"action", action},
            {"params", {
                {"symbols", ss.str()}
            }}
        };

        websocketpp::lib::error_code ec;
        m_client.send(m_hdl, msg.dump(), websocketpp::frame::opcode::text, ec);
        if (ec) {
            std::cerr << "Error sending " << action << " message: " << ec.message() << std::endl;
        } else {
            std::cout << "Sent " << action << " request for: " << ss.str() << std::endl;
        }
    }

    // --- Event Handlers ---

    void on_open(websocketpp::connection_hdl hdl) {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_is_open = true;
        std::cout << "Connection opened. Ready to subscribe to symbols." << std::endl;
    }

    void on_close(websocketpp::connection_hdl hdl) {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_is_open = false;
        std::cout << "Connection closed." << std::endl;
    }

    void on_fail(websocketpp::connection_hdl hdl) {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_is_open = false;
        client::connection_ptr con = m_client.get_con_from_hdl(hdl);
        std::cerr << "Connection failed. Reason: " << con->get_ec().message() << std::endl;
    }

    void on_message(websocketpp::connection_hdl hdl, client::message_ptr msg) {
        try {
            auto j = json::parse(msg->get_payload());
            std::cout << "\n<-- RECV: " << j.dump(2) << "\n> "; // Pretty print JSON and re-draw prompt
        } catch (const json::parse_error& e) {
            std::cerr << "JSON Parse Error: " << e.what() << std::endl;
            std::cout << "\n<-- RECV RAW: " << msg->get_payload() << "\n> ";
        }
    }

    context_ptr on_tls_init(websocketpp::connection_hdl) {
        context_ptr ctx = websocketpp::lib::make_shared<boost::asio::ssl::context>(boost::asio::ssl::context::sslv23);
        try {
            ctx->set_options(boost::asio::ssl::context::default_workarounds |
                             boost::asio::ssl::context::no_sslv2 |
                             boost::asio::ssl::context::no_sslv3 |
                             boost::asio::ssl::context::single_dh_use);
        } catch (std::exception& e) {
            std::cerr << "Error in TLS initialization: " << e.what() << std::endl;
        }
        return ctx;
    }

private:
    client m_client;
    websocketpp::connection_hdl m_hdl;
    std::thread m_client_thread;
    std::mutex m_mutex;
    bool m_is_open;
};

void print_usage() {
    std::cout << "\nAvailable Commands:\n"
              << "  sub <symbol1> [symbol2] ... - Subscribe to symbols (e.g., sub AAPL GOOGL)\n"
              << "  unsub <symbol1> [symbol2] ... - Unsubscribe from symbols\n"
              << "  help                        - Show this help message\n"
              << "  exit                        - Disconnect and close the application\n" << std::endl;
}

int main() {
    std::string api_key;
    std::cout << "Please enter your Twelve Data API key: ";
    std::getline(std::cin, api_key);

    if (api_key.empty() || api_key == "YOUR_API_KEY") {
        std::cerr << "A valid API key is required." << std::endl;
        return 1;
    }

    WebSocketClient ws_client;
    ws_client.connect(api_key);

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

    std::cout << "Closing connection..." << std::endl;
    ws_client.close();
    std::cout << "Goodbye!" << std::endl;

    return 0;
}

