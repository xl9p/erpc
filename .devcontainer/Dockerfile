FROM debian:bookworm-slim

RUN apt-get update && apt-get install -y \
    git build-essential python3 cmake ninja-build bison flex \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /workspace