# Twelve Data WebSocket C++ Client

## Repo简介

这是一个用于连接 TwelveData.com WebSocket API 的交互式 C++ 命令行应用程序。该应用程序允许用户实时流式传输各种金融工具的价格数据，包括股票、外汇和加密货币。

### 主要功能

- **交互式控制台**：动态订阅和取消订阅符号，无需重启客户端
- **多线程设计**：用户输入和 WebSocket 通信在独立线程上运行，提供非阻塞的用户体验
- **现代 C++**：使用 C++11 特性和标准库构建
- **安全连接**：使用 TLS/WSS 与 Twelve Data API 进行安全通信

### 技术栈

- **编程语言**：C++11
- **主要依赖**：
  - Boost (1.58+) - 用于 Asio、system 和 thread 组件
  - OpenSSL (1.1.1+) - 用于 TLS/WSS 安全连接
  - websocketpp (0.8.2+) - WebSocket 功能的头文件库
  - nlohmann/json (3.0.0+) - 易于使用的 JSON 解析库

### 项目结构

```
b1296_pre/
├── twelvedata_client.cpp  # 主程序文件（包含 WebSocketClient 类）
├── README.md               # 使用说明
├── Dockerfile              # Docker 配置
└── build_docker.sh         # Docker 构建脚本
```

### 核心组件

**WebSocketClient 类**：
- 管理与 Twelve Data WebSocket API 的连接
- 处理订阅和取消订阅操作
- 管理 WebSocket 事件（打开、关闭、失败、消息）
- 线程安全的连接状态管理

**主要方法**：
- `connect()` - 连接到 WebSocket 服务器
- `subscribe()` - 订阅符号列表
- `unsubscribe()` - 取消订阅符号列表
- `close()` - 关闭连接

### 使用方式

1. 编译程序：
   ```bash
   g++ twelvedata_client.cpp -o twelve_data_client -I third_party/websocketpp/ -lboost_system -lssl -lcrypto -lpthread -std=c++11
   ```

2. 运行程序并输入 API 密钥

3. 使用交互式命令：
   - `sub <symbol1> [symbol2] ...` - 订阅符号
   - `unsub <symbol1> [symbol2] ...` - 取消订阅符号
   - `help` - 显示帮助信息
   - `exit` - 退出程序

## 题目Prompt

This is a simple project to access market data from TwelveData.com. Now, I'd like to evolve this into a more robust, production-quality application. Could you help refactor and extend the codebase with the following improvements?
* Update the code to improve he maintainability and scalability. 
* Automate the project build, create a Makefile to improve maintainability and ease of use, for example, CMake
* Add logging support to log warnings, errors, and info to a file. A configurable log level at the class level to decide which logs go to a file. 
  example: class1: info, errors, warning, debug to log file,
                  class2: info, errors, to log file.

## PR链接

https://github.com/ncepudlgc/b1296_pre/pull/1
