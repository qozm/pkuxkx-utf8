# 北大侠客行（pkuxkx）UTF-8 版运行环境
# 只负责编译 FluffOS v2019 驱动，MUDLIB 通过 volume 挂载到 /mud
FROM ubuntu:22.04 AS builder

ARG FLUFFOS_TAG=v2019.20220507

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        ca-certificates git cmake make g++ bison \
        libssl-dev libicu-dev libjemalloc-dev zlib1g-dev \
        libpcre3-dev libmariadb-dev libmariadb-dev-compat \
    && rm -rf /var/lib/apt/lists/*

RUN git config --global http.postBuffer 1048576000 \
    && for i in 1 2 3 4 5; do \
         git clone --depth 1 --branch ${FLUFFOS_TAG} \
           https://github.com/fluffos/fluffos.git /src/fluffos \
         && break; \
         rm -rf /src/fluffos; \
         sleep 5; \
       done \
    && test -f /src/fluffos/CMakeLists.txt

RUN cmake -S /src/fluffos -B /src/fluffos/build \
        -DCMAKE_BUILD_TYPE=Release \
        -DMARCH_NATIVE=OFF \
        -DCMAKE_INSTALL_PREFIX=/usr/local \
    && cmake --build /src/fluffos/build -j"$(nproc)" \
    && cmake --install /src/fluffos/build

FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive \
    LANG=C.UTF-8 \
    LC_ALL=C.UTF-8

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        ca-certificates tzdata \
        libstdc++6 libicu70 libssl3 libjemalloc2 zlib1g libmariadb3 \
    && rm -rf /var/lib/apt/lists/* \
    && ln -snf /usr/share/zoneinfo/Asia/Shanghai /etc/localtime

COPY --from=builder /usr/local/bin/driver /usr/local/bin/driver
COPY docker/entrypoint.sh /usr/local/bin/entrypoint.sh
RUN chmod +x /usr/local/bin/entrypoint.sh

WORKDIR /mud

EXPOSE 5555 6666 8888

ENTRYPOINT ["/usr/local/bin/entrypoint.sh"]
CMD ["config.ini"]
