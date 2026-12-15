# ---------- Stage 1: build ----------
FROM ubuntu:24.04 AS build

RUN apt-get update && apt-get install -y --no-install-recommends \
        build-essential cmake pkg-config libpqxx-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY CMakeLists.txt .
COPY include/ include/
COPY src/ src/

RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
    && cmake --build build -j"$(nproc)"

# ---------- Stage 2: runtime ----------
FROM ubuntu:24.04

# Only the runtime library is needed here (smaller image)
RUN apt-get update && apt-get install -y --no-install-recommends \
        libpqxx-7.8t64 \
    && rm -rf /var/lib/apt/lists/*

# Do not run as root
# The logs folder is created here so a named volume mounted on it
# gets the right owner (sisapp) and the app can write sis.log
RUN useradd --create-home sisapp \
    && mkdir -p /home/sisapp/logs \
    && chown sisapp:sisapp /home/sisapp/logs
USER sisapp
WORKDIR /home/sisapp
ENV LOG_FILE=/home/sisapp/logs/sis.log

COPY --from=build /app/build/sis /usr/local/bin/sis

ENTRYPOINT ["sis"]
CMD ["help"]
