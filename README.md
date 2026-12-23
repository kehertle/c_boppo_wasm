# Boppo C bindings

[Boppo Wasm API](https://developer.boppo.com/docs/wasm/).

##  Docker

This is meant to use docker.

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

## License

The bindings, activities, and build scripts are available under the [MIT License](LICENSE).
You may use, modify, distribute, and sell them for any purpose. Include the copyright
and permission notices with copies or substantial portions of the software.

The software is provided as is, without warranty. The license disclaims liability
for claims and damages to the extent permitted by law. Third-party tools and
dependencies retain their own licenses.
