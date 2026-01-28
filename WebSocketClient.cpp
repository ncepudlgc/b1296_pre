#include "WebSocketClient.h"
#include <nlohmann/json.hpp>
#include <sstream>
#include <iostream>

using json = nlohmann::json;

WebSocketClient::WebSocketClient() : m_is_open(false), m_logger(Logger::getLogger("WebSocketClient")) {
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
    
    m_logger.info("WebSocketClient initialized");
}

WebSocketClient::~WebSocketClient() {
    close();
    m_logger.info("WebSocketClient destroyed");
}

void WebSocketClient::connect(const std::string& api_key) {
    std::string uri = "wss://ws.twelvedata.com/v1/quotes/price?apikey=" + api_key;
    websocketpp::lib::error_code ec;
    client::connection_ptr con = m_client.get_connection(uri, ec);
    if (ec) {
        m_logger.error("Could not create connection: " + ec.message());
        std::cerr << "Could not create connection: " << ec.message() << std::endl;
        return;
    }

    m_hdl = con->get_handle();
    m_client.connect(con);
    m_logger.info("Attempting to connect to: " + uri);

    // Start the client's processing loop in a new thread
    m_client_thread = std::thread(&client::run, &m_client);
}

void WebSocketClient::close() {
    if (!m_is_open) {
        m_logger.debug("Connection already closed");
        return;
    }
    websocketpp::lib::error_code ec;
    m_client.close(m_hdl, websocketpp::close::status::going_away, "", ec);
    if (ec) {
        m_logger.error("Error closing connection: " + ec.message());
        std::cerr << "Error closing connection: " << ec.message() << std::endl;
    } else {
        m_logger.info("Connection closed successfully");
    }
    if (m_client_thread.joinable()) {
        m_client_thread.join();
    }
}

bool WebSocketClient::isOpen() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_is_open;
}

void WebSocketClient::subscribe(const std::vector<std::string>& symbols) {
    m_logger.info("Subscribing to " + std::to_string(symbols.size()) + " symbol(s)");
    send_action("subscribe", symbols);
}

void WebSocketClient::unsubscribe(const std::vector<std::string>& symbols) {
    m_logger.info("Unsubscribing from " + std::to_string(symbols.size()) + " symbol(s)");
    send_action("unsubscribe", symbols);
}

void WebSocketClient::send_action(const std::string& action, const std::vector<std::string>& symbols) {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (!m_is_open) {
        m_logger.warning("Connection is not open. Cannot send " + action + " message.");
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
        m_logger.error("Error sending " + action + " message: " + ec.message());
        std::cerr << "Error sending " << action << " message: " << ec.message() << std::endl;
    } else {
        m_logger.debug("Sent " + action + " request for: " + ss.str());
        std::cout << "Sent " << action << " request for: " << ss.str() << std::endl;
    }
}

void WebSocketClient::on_open(websocketpp::connection_hdl hdl) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_is_open = true;
    m_logger.info("Connection opened successfully");
    std::cout << "Connection opened. Ready to subscribe to symbols." << std::endl;
}

void WebSocketClient::on_close(websocketpp::connection_hdl hdl) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_is_open = false;
    m_logger.info("Connection closed");
    std::cout << "Connection closed." << std::endl;
}

void WebSocketClient::on_fail(websocketpp::connection_hdl hdl) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_is_open = false;
    client::connection_ptr con = m_client.get_con_from_hdl(hdl);
    std::string errorMsg = "Connection failed. Reason: " + con->get_ec().message();
    m_logger.error(errorMsg);
    std::cerr << errorMsg << std::endl;
}

void WebSocketClient::on_message(websocketpp::connection_hdl hdl, client::message_ptr msg) {
    try {
        auto j = json::parse(msg->get_payload());
        m_logger.debug("Received message: " + j.dump());
        std::cout << "\n<-- RECV: " << j.dump(2) << "\n> "; // Pretty print JSON and re-draw prompt
    } catch (const json::parse_error& e) {
        m_logger.error("JSON Parse Error: " + std::string(e.what()));
        std::cerr << "JSON Parse Error: " << e.what() << std::endl;
        std::cout << "\n<-- RECV RAW: " << msg->get_payload() << "\n> ";
    }
}

context_ptr WebSocketClient::on_tls_init(websocketpp::connection_hdl) {
    context_ptr ctx = websocketpp::lib::make_shared<boost::asio::ssl::context>(boost::asio::ssl::context::sslv23);
    try {
        ctx->set_options(boost::asio::ssl::context::default_workarounds |
                         boost::asio::ssl::context::no_sslv2 |
                         boost::asio::ssl::context::no_sslv3 |
                         boost::asio::ssl::context::single_dh_use);
        m_logger.debug("TLS context initialized successfully");
    } catch (std::exception& e) {
        m_logger.error("Error in TLS initialization: " + std::string(e.what()));
        std::cerr << "Error in TLS initialization: " << e.what() << std::endl;
    }
    return ctx;
}
