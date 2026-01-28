#ifndef WEBSOCKET_CLIENT_H
#define WEBSOCKET_CLIENT_H

#include <websocketpp/config/asio_client.hpp>
#include <websocketpp/client.hpp>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include "Logger.h"

// Define types for convenience
typedef websocketpp::client<websocketpp::config::asio_tls_client> client;
typedef websocketpp::lib::shared_ptr<boost::asio::ssl::context> context_ptr;
using websocketpp::lib::placeholders::_1;
using websocketpp::lib::placeholders::_2;
using websocketpp::lib::bind;

class WebSocketClient {
public:
    // Constructor: initializes the client and sets up handlers.
    WebSocketClient();
    
    // Destructor: ensures proper cleanup
    ~WebSocketClient();

    // Connects to the WebSocket server in a separate thread.
    void connect(const std::string& api_key);

    // Closes the WebSocket connection.
    void close();

    // Subscribes to a list of symbols.
    void subscribe(const std::vector<std::string>& symbols);

    // Unsubscribes from a list of symbols.
    void unsubscribe(const std::vector<std::string>& symbols);
    
    // Check if connection is open
    bool isOpen() const;

private:
    // Generic method to send subscribe/unsubscribe actions.
    void send_action(const std::string& action, const std::vector<std::string>& symbols);

    // --- Event Handlers ---
    void on_open(websocketpp::connection_hdl hdl);
    void on_close(websocketpp::connection_hdl hdl);
    void on_fail(websocketpp::connection_hdl hdl);
    void on_message(websocketpp::connection_hdl hdl, client::message_ptr msg);
    context_ptr on_tls_init(websocketpp::connection_hdl);

private:
    client m_client;
    websocketpp::connection_hdl m_hdl;
    std::thread m_client_thread;
    std::mutex m_mutex;
    bool m_is_open;
    Logger& m_logger;
};

#endif // WEBSOCKET_CLIENT_H
