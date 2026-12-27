# Build environment: tools only. Your code.bin and the compilers (tools_cache/) stay in the mounted checkout.
#
#   docker build --platform linux/amd64 -t rem3d-build docker/
FROM --platform=linux/amd64 ubuntu:24.04

ARG WIBO_VERSION=1.2.0
ARG WIBO_SHA256=2575d3b0a2f408b2c2b0850db56f1af5d005a138394a6774eba77b6708ecc304

ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
        ca-certificates curl git python3 python3-pip binutils-arm-none-eabi \
    && rm -rf /var/lib/apt/lists/*

# wibo runs the 32-bit Windows ARM compiler.
RUN curl -fsSL -o /usr/local/bin/wibo \
        https://github.com/decompals/wibo/releases/download/${WIBO_VERSION}/wibo-i686 \
    && echo "${WIBO_SHA256}  /usr/local/bin/wibo" | sha256sum -c - \
    && chmod +x /usr/local/bin/wibo

COPY requirements.txt /tmp/requirements.txt
RUN pip3 install --no-cache-dir --break-system-packages -r /tmp/requirements.txt && rm /tmp/requirements.txt

# The mounted checkout belongs to your user, not to root: let git read it.
RUN git config --system --add safe.directory '*'
