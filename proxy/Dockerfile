
# Etapa 1: Build
FROM debian:bookworm AS build

RUN apt-get update && apt-get install -y --no-install-recommends \
    g++ \
    libcurl4-openssl-dev \
    nlohmann-json3-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /src

COPY . .

RUN g++ -std=c++20 -O2 -Wall -Wextra -o proxy \
    src/main.cpp \
    src/util/SocketAuxiliar.cpp \
    src/util/Keypressed.hpp \
    src/net/SocketsComunication.cpp \
    src/net/sockets/MainSocket.cpp \
    src/net/sockets/ClientSocket.cpp \
    src/net/sockets/BackendSocket.cpp \
    src/balancer/types/RoundRobin.cpp \
    -lcurl

# Etapa 2: Runtime
FROM debian:bookworm-slim

RUN apt-get update && apt-get install -y --no-install-recommends \
    libcurl4 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY --from=build /src/proxy /usr/local/bin/proxy

COPY --from=build /src/src/config/ ./config/

EXPOSE 3000

CMD ["proxy"]
