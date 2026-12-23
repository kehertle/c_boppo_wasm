FROM rust:1-bookworm AS cli
RUN apt-get update && apt-get install -y --no-install-recommends libudev-dev
RUN cargo install --locked --version 0.2.2 boppo_cli

FROM ghcr.io/webassembly/wasi-sdk:wasi-sdk-35
RUN apt-get update && apt-get install -y --no-install-recommends libudev1 ca-certificates clangd \
    && rm -rf /var/lib/apt/lists/*
COPY --from=cli /usr/local/cargo/bin/boppo /usr/local/bin/
ENV PATH="/opt/wasi-sdk/bin:${PATH}"
WORKDIR /src
CMD ["tail", "-f", "/etc/hostname"]
