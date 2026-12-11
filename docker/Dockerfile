# 北大侠客行（pkuxkx）UTF-8 版运行镜像
# FluffOS v2019 驱动预编译镜像（源码：harness-2 esxi-project/fluffos master，
# commit d8c40ee = v2019.20220507）。CI 不再从 GitHub 现场克隆+编译，
# 避免 DPI 掐流导致单次数十分钟重试。
# 运行时依赖：驱动为动态链接，需要 libmariadb3 / libicu70 / libpcre2-8-0 /
# libffi8 等（原 Dockerfile 装的 libpcre3 是错的，驱动实际链接 PCRE2）。
ARG FLUFFOS_DRIVER_IMAGE=harness.cloudops.eu.org/esxi-project/docker-esxi-harness/ci-images/fluffos-driver:v2019.20220507
FROM ${FLUFFOS_DRIVER_IMAGE} AS builder

FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive \
    LANG=C.UTF-8 \
    LC_ALL=C.UTF-8

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        ca-certificates tzdata \
        libstdc++6 libicu70 libssl3 libjemalloc2 zlib1g libmariadb3 \
        libpcre2-8-0 libffi8 \
    && rm -rf /var/lib/apt/lists/* \
    && ln -snf /usr/share/zoneinfo/Asia/Shanghai /etc/localtime

COPY --from=builder /usr/local/bin/driver /usr/local/bin/driver
COPY docker/entrypoint.sh /usr/local/bin/entrypoint.sh
RUN chmod +x /usr/local/bin/entrypoint.sh

# MUDLIB 内置到镜像；部署时首次运行会播种到宿主机持久化目录 /opt/pkuxkx/mud
COPY . /mud

WORKDIR /mud

EXPOSE 5555 6666 8888

ENTRYPOINT ["/usr/local/bin/entrypoint.sh"]
CMD ["config.ini"]
