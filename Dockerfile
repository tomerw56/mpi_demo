FROM ubuntu:22.04

RUN apt-get update && \
    apt-get install -y \
        build-essential \
        libopenmpi-dev \
        openmpi-bin

WORKDIR /mpi

COPY . /mpi

# Build both master & worker
RUN mpic++ -std=c++17 master.cpp -o master
RUN mpic++ -std=c++17 worker.cpp -o worker
