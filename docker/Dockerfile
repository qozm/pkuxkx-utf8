# 北大侠客行（pkuxkx）UTF-8 版运行环境
# 只负责编译 FluffOS v2019 驱动，MUDLIB 通过 volume 挂载到 /mud
FROM ubuntu:22.04 AS builder

ARG FLUFFOS_TAG=v2019.20220507

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        ca-certificates curl cmake make g++ bison \
        libssl-dev libicu-dev libjemalloc-dev zlib1g-dev \
        libpcre3-dev libmariadb-dev libmariadb-dev-compat \
    && rm -rf /var/lib/apt/lists/*

RUN curl -fsSL --retry 5 --retry-delay 3 --retry-all-errors \
        "https://codeload.github.com/fluffos/fluffos/tar.gz/refs/tags/${FLUFFOS_TAG}" \
        -o /tmp/fluffos.tar.gz \
    && mkdir -p /src/fluffos \
    && tar -xzf /tmp/fluffos.tar.gz -C /src/fluffos --strip-components=1 \
    && rm /tmp/fluffos.tar.gz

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
