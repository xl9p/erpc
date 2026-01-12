FROM debian:trixie-slim

RUN apt-get update && apt-get install -y \
    git build-essential g++-mingw-w64-i686 g++-mingw-w64-x86-64 python3 python3-pip cmake bison flex socat \
    && rm -rf /var/lib/apt/lists/*

RUN export LC_ALL=C

WORKDIR /workspace