FROM debian:trixie-slim

RUN apt-get update && apt-get install -y \
    git build-essential g++-mingw-w64-i686 python3 python3-pip cmake bison flex socat \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /workspace