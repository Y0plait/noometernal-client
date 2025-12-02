FROM alpine:latest

RUN apk add --no-cache \
    gcc \
    g++ \
    musl-dev \
    make \
    cmake \
    ffmpeg \
    ffmpeg-dev \
    git \
    curl \
    pkgconfig \
    linux-headers \
    xorg-server-dev \
    libx11-dev \
    libxrandr-dev \
    libxinerama-dev \
    libxcursor-dev \
    libxi-dev

COPY . /client-code

WORKDIR /client-code

# rebuild
# docker build -t registry.gitlab.com/sco-chartreux/3ics-25-26/moulin-anton/projet-c/noometernal-client .
# docker push registry.gitlab.com/sco-chartreux/3ics-25-26/moulin-anton/projet-c/noometernal-client