# ======================================
# STAGE 1: BUILD
# ======================================

FROM debian:bookworm-slim AS builder

RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    libargon2-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /src

COPY . .

RUN cmake -S . -B build \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_INSTALL_PREFIX=/opt/converter

RUN cmake --build build --parallel

RUN cmake --install build


# ======================================
# STAGE 2: RUNTIME
# ======================================

FROM debian:bookworm-slim

RUN apt-get update && apt-get install -y \
    libargon2-1 \
    coreutils \
    ncurses-bin \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY --from=builder /opt/converter/bin/converter /app/converter

RUN useradd --create-home converteruser

USER converteruser

ENV TERM=xterm

ENTRYPOINT ["/app/converter"]


