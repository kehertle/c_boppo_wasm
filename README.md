# Boppo C bindings

[Boppo Wasm API](https://developer.boppo.com/docs/wasm/).

##  Docker

Its easiest to use the docker image to build.

Step 1 is to build
```
docker compose -f docker/docker-compose.yaml build
```

Step 2 is to run
```
docker compose -f docker/docker-compose.yaml up -d
```

Step 3 is to run any command you want in the container.
```
docker compose -f docker/docker-compose.yaml exec bash
```

I use vscode and setup a compatibility "clangd" to support intellisense so I don't have to attach to the container using vscode dev containers.

## Build from the repository root

    cmake -S . -B build
    cmake --build build

All the activities listed in the top level CMakeLists.txt will build. 

Refer to activities README.md for information as well.

