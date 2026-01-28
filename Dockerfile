# Use Ubuntu as base for C++ development
FROM ubuntu:22.04

# Prevent interactive prompts during package installation
ENV DEBIAN_FRONTEND=noninteractive

# Install C++ development tools and dependencies
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    g++ \
    libboost-system-dev \
    libboost-thread-dev \
    libssl-dev \
    libwebsocketpp-dev \
    nlohmann-json3-dev \
    pkg-config \
    git \
    vim \
    curl \
    && rm -rf /var/lib/apt/lists/*

# Set working directory
WORKDIR /workspace

# Copy project files
COPY . .

# Default to bash shell for development
CMD ["/bin/bash"]