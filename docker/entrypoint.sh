#!/bin/sh
set -e

# MUDLIB 运行时需要写入的目录
mkdir -p binaries log data

exec /usr/local/bin/driver "$@"
