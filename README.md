# Twelve Data WebSocket C++ Client

This is an interactive C++ command-line application for connecting to the [Twelve Data](https://twelvedata.com/) WebSocket API. It allows you to stream real-time price data for various financial instruments, including stocks, forex, and cryptocurrencies.

## Features

* **Interactive Console**: Dynamically subscribe and unsubscribe to symbols without restarting the client.
* **Multi-threaded Design**: User input and WebSocket communication run on separate threads for a non-blocking user experience.
* **Modern C++**: Built using C++11 features and standard libraries.
* **Secure Connection**: Uses TLS/WSS for secure communication with the Twelve Data API.

## Dependencies

Before building, need to install the following third-party libraries.

| Library | Version | Description |
| :--- | :--- | :--- |
| [Boost](https://www.boost.org/) | 1.58+ | Required by `websocketpp` for Asio, system, and thread components. |
| [OpenSSL](https://www.openssl.org/) | 1.1.1+ | Required for TLS/WSS secure connections. |
| [websocketpp](https://github.com/zaphoyd/websocketpp) | 0.8.2+ | A header-only library for WebSocket functionality. |
| [nlohmann/json](https://github.com/nlohmann/json) | 3.0.0+ | A header-only library for easy JSON parsing. |

### Installation

#### 1. Boost, OpenSSL & nlohmann/json

Install these libraries using system's package manager.

- **On Debian/Ubuntu:**
  ```bash
  sudo apt-get update && sudo apt-get install libboost-all-dev libssl-dev nlohmann-json3-dev
  ```

- **On Fedora/CentOS/RHEL:**
  ```bash
  sudo dnf install boost-devel openssl-devel
  ```
  For nlohmann/json follow 
  ```bash
  git clone https://github.com/nlohmann/json.git
  cd json
  mkdir build && cd build
  cmake -DJSON_BuildTests=OFF ..
  sudo make install
   ```

- **On macOS (using Homebrew):**
  ```bash
  brew install boost openssl nlohmann-json
  ```

#### Install Header-Only Libraries (websocketpp)

```bash
# Create a directory for third-party libraries
mkdir third_party
cd third_party

# Add websocketpp as a submodule
git clone [https://github.com/zaphoyd/websocketpp.git](https://github.com/zaphoyd/websocketpp.git)

```

## Project Structure

```
twelvedata_client
├── twelvedata_client.cpp
└── third_party/
    └── websocketpp/
        └── ... (websocketpp library contents)
```

## Building the Application

```bash
# 1. Build using g++
g++ twelvedata_client.cpp -o twelve_data_client -I third_party/websocketpp/ -lboost_system -lssl -lcrypto -lpthread -std=c++11

# 2. The executable will be created 
#    Run it:
./twelvedata_client
```

## Usage

1.  Run the executable twelvedata_client
2.  When prompted, enter Twelve Data API key. Get a free key from the [Twelve Data website](https://twelvedata.com/apikey).
3.  Once the connection is open, use the following commands in the interactive console:

    - `sub <symbol1> [symbol2] ...`: Subscribe to one or more symbols.
      - *Example:* `sub AAPL TSLA EUR/USD BTC/USD`

    - `unsub <symbol1> [symbol2] ...`: Unsubscribe from symbols.
      - *Example:* `unsub TSLA`

    - `help`: Show the list of available commands.

    - `exit`: Disconnect from the server and close the application.

## API Documentation

For more details on the WebSocket messages and available data, refer to the official Twelve Data documentation:

-   [WebSocket Documentation](https://twelvedata.com/docs#websockets)
-   [WebSocket Support Articles](https://support.twelvedata.com/en/collections/3175303-websocket)
