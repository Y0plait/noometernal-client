FROM debian:bookworm-slim

# Install build dependencies
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    pkg-config \
    git \
    libavcodec-dev \
    libavformat-dev \
    libavutil-dev \
    libswresample-dev \
    libswscale-dev \
    libx11-dev \
    libxrandr-dev \
    libxcursor-dev \
    libxi-dev \
    libxinerama-dev \
    libxext-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy project files (assuming submodules are already initialized locally)
COPY . .

# Build the project
RUN make all

# Set the binary as entrypoint
ENTRYPOINT ["/app/build/noometernal-client"]