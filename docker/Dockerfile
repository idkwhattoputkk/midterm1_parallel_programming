FROM ubuntu:20.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    build-essential \
    g++ \
    make \
    libopenmpi-dev \
    openmpi-bin \
    wget \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY src/ ./src/
COPY Makefile ./

RUN make mpi_filterer

RUN mkdir -p images results

EXPOSE 22

CMD ["/bin/bash"]
