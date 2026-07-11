FROM ubuntu:24.04
RUN apt-get update && apt-get install -y build-essential && rm -rf /var/lib/apt/lists/*
WORKDIR /forge
COPY . .
RUN make
ENTRYPOINT ["./forge"]
# docker build -t shellforge . && docker run -it shellforge
# Then: readelf, strace inside the container, and observe the isolated PID namespace
# (your shell sees itself as a low PID) — the course's concepts, running in production form.
